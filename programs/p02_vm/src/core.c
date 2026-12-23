#include "core.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define VM_STACK_MAX  256
#define VM_LOCAL_MAX  16
#define VM_CALL_MAX   64
#define VM_MAX_LABELS 96

/* ------------------------------------------------------------------ */
/* Virtual machine                                                     */
/* ------------------------------------------------------------------ */

int vm_run(const uint8_t *code, size_t len, vm_put_fn put, void *user)
{
    uint64_t stack[VM_STACK_MAX];
    uint64_t locals[VM_LOCAL_MAX];
    uint32_t rets[VM_CALL_MAX];
    unsigned sp = 0, rsp = 0;
    size_t ip = 0;
    int i;

    for (i = 0; i < VM_LOCAL_MAX; ++i) {
        locals[i] = 0;
    }

    for (;;) {
        unsigned op;
        if (ip >= len) {
            return VM_E_IP;
        }
        op = (unsigned)code[ip++];

        switch (op) {
        case OP_HALT:
            return VM_OK;

        case OP_PUSH:
            if (ip + 1 > len) return VM_E_IP;
            if (sp >= VM_STACK_MAX) return VM_E_STACK;
            stack[sp++] = (uint64_t)code[ip++];
            break;

        case OP_PUSH16: {
            uint64_t v;
            if (ip + 2 > len) return VM_E_IP;
            v = (uint64_t)code[ip] | ((uint64_t)code[ip + 1] << 8);
            ip += 2;
            if (sp >= VM_STACK_MAX) return VM_E_STACK;
            stack[sp++] = v;
            break;
        }

        case OP_DUP:
            if (sp == 0 || sp >= VM_STACK_MAX) return VM_E_STACK;
            stack[sp] = stack[sp - 1];
            sp++;
            break;

        case OP_DROP:
            if (sp == 0) return VM_E_STACK;
            sp--;
            break;

        case OP_ADD: case OP_SUB: case OP_MUL: case OP_DIV: case OP_MOD:
        case OP_AND: case OP_OR: case OP_XOR: case OP_SHL: case OP_SHR:
        case OP_LT: case OP_EQ: {
            uint64_t a, b, r;
            if (sp < 2) return VM_E_STACK;
            b = stack[--sp];
            a = stack[--sp];
            switch (op) {
            case OP_ADD: r = a + b; break;
            case OP_SUB: r = a - b; break;
            case OP_MUL: r = a * b; break;
            case OP_DIV: if (b == 0) return VM_E_DIV; r = a / b; break;
            case OP_MOD: if (b == 0) return VM_E_DIV; r = a % b; break;
            case OP_AND: r = a & b; break;
            case OP_OR:  r = a | b; break;
            case OP_XOR: r = a ^ b; break;
            case OP_SHL: r = (b >= 64) ? 0 : (a << b); break;
            case OP_SHR: r = (b >= 64) ? 0 : (a >> b); break;
            case OP_LT:  r = (a < b) ? 1 : 0; break;
            default:     r = (a == b) ? 1 : 0; break; /* OP_EQ */
            }
            stack[sp++] = r;
            break;
        }

        case OP_NEG:
            if (sp == 0) return VM_E_STACK;
            stack[sp - 1] = (uint64_t)0 - stack[sp - 1];
            break;

        case OP_NOT:
            if (sp == 0) return VM_E_STACK;
            stack[sp - 1] = ~stack[sp - 1];
            break;

        case OP_JMP: {
            size_t t;
            if (ip + 2 > len) return VM_E_IP;
            t = (size_t)code[ip] | ((size_t)code[ip + 1] << 8);
            ip = t;
            if (ip > len) return VM_E_IP;
            break;
        }

        case OP_JZ: case OP_JNZ: {
            size_t t;
            uint64_t v;
            if (ip + 2 > len) return VM_E_IP;
            t = (size_t)code[ip] | ((size_t)code[ip + 1] << 8);
            ip += 2;
            if (sp == 0) return VM_E_STACK;
            v = stack[--sp];
            if ((op == OP_JZ) ? (v == 0) : (v != 0)) {
                if (t > len) return VM_E_IP;
                ip = t;
            }
            break;
        }

        case OP_LOAD: {
            unsigned idx;
            if (ip + 1 > len) return VM_E_IP;
            idx = (unsigned)code[ip++];
            if (idx >= VM_LOCAL_MAX) return VM_E_LOCAL;
            if (sp >= VM_STACK_MAX) return VM_E_STACK;
            stack[sp++] = locals[idx];
            break;
        }

        case OP_STORE: {
            unsigned idx;
            if (ip + 1 > len) return VM_E_IP;
            idx = (unsigned)code[ip++];
            if (idx >= VM_LOCAL_MAX) return VM_E_LOCAL;
            if (sp == 0) return VM_E_STACK;
            locals[idx] = stack[--sp];
            break;
        }

        case OP_PRINT:
            if (sp == 0) return VM_E_STACK;
            if (put != NULL) put(user, stack[--sp]);
            else sp--;
            break;

        case OP_CALL: {
            size_t t;
            if (ip + 2 > len) return VM_E_IP;
            t = (size_t)code[ip] | ((size_t)code[ip + 1] << 8);
            ip += 2;
            if (t > len) return VM_E_IP;
            if (rsp >= VM_CALL_MAX) return VM_E_CALL;
            rets[rsp++] = (uint32_t)ip;
            ip = t;
            break;
        }

        case OP_RET:
            if (rsp == 0) return VM_E_CALL;
            ip = (size_t)rets[--rsp];
            break;

        case OP_SWAP: {
            uint64_t t;
            if (sp < 2) return VM_E_STACK;
            t = stack[sp - 1];
            stack[sp - 1] = stack[sp - 2];
            stack[sp - 2] = t;
            break;
        }

        case OP_OVER:
            if (sp < 2 || sp >= VM_STACK_MAX) return VM_E_STACK;
            stack[sp] = stack[sp - 2];
            sp++;
            break;

        case OP_ROT: {
            uint64_t a, b, c;
            if (sp < 3) return VM_E_STACK;
            a = stack[sp - 3];
            b = stack[sp - 2];
            c = stack[sp - 1];
            stack[sp - 3] = b;
            stack[sp - 2] = c;
            stack[sp - 1] = a;
            break;
        }

        default:
            return VM_E_OP;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Assembler                                                           */
/* ------------------------------------------------------------------ */

typedef struct {
    char name[24];
    uint32_t addr;
} vm_label;

static const struct {
    const char *name;
    int op;
    int operand; /* 0 none, 1 imm8, 2 imm16, 3 label16 */
} vm_ops[] = {
    { "halt",  OP_HALT,  0 },
    { "push",  OP_PUSH,  1 },
    { "push16",OP_PUSH16,2 },
    { "dup",   OP_DUP,   0 },
    { "drop",  OP_DROP,  0 },
    { "add",   OP_ADD,   0 },
    { "sub",   OP_SUB,   0 },
    { "mul",   OP_MUL,   0 },
    { "div",   OP_DIV,   0 },
    { "mod",   OP_MOD,   0 },
    { "neg",   OP_NEG,   0 },
    { "and",   OP_AND,   0 },
    { "or",    OP_OR,    0 },
    { "xor",   OP_XOR,   0 },
    { "shl",   OP_SHL,   0 },
    { "shr",   OP_SHR,   0 },
    { "not",   OP_NOT,   0 },
    { "lt",    OP_LT,    0 },
    { "eq",    OP_EQ,    0 },
    { "jmp",   OP_JMP,   3 },
    { "jz",    OP_JZ,    3 },
    { "jnz",   OP_JNZ,   3 },
    { "load",  OP_LOAD,  1 },
    { "store", OP_STORE, 1 },
    { "print", OP_PRINT, 0 },
    { "call",  OP_CALL,  3 },
    { "ret",   OP_RET,   0 },
    { "swap",  OP_SWAP,  0 },
    { "over",  OP_OVER,  0 },
    { "rot",   OP_ROT,   0 }
};

#define VM_NUM_OPS ((int)(sizeof(vm_ops) / sizeof(vm_ops[0])))

static int is_ident(const char *s)
{
    size_t i;
    if (s[0] == '\0') return 0;
    if (!(isalpha((unsigned char)s[0]) || s[0] == '_')) return 0;
    for (i = 1; s[i] != '\0'; ++i) {
        if (!(isalnum((unsigned char)s[i]) || s[i] == '_')) return 0;
    }
    return 1;
}

static int parse_u64(const char *s, uint64_t *out)
{
    char *ep = NULL;
    unsigned long long v;
    if (s[0] == '\0' || s[0] == '-' || s[0] == '+') return 0;
    v = strtoull(s, &ep, 0);
    if (ep == s || *ep != '\0') return 0;
    *out = (uint64_t)v;
    return 1;
}

static int find_label(const vm_label *labels, int n, const char *name, uint32_t *addr)
{
    int i;
    for (i = 0; i < n; ++i) {
        if (strcmp(labels[i].name, name) == 0) {
            *addr = labels[i].addr;
            return 1;
        }
    }
    return 0;
}

static char *trim(char *s)
{
    char *e;
    while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n') s++;
    e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n')) e--;
    *e = '\0';
    return s;
}

size_t vm_assemble(const char *text, size_t len, uint8_t *out, size_t outcap,
                   int *err_line, int *too_big)
{
    vm_label labels[VM_MAX_LABELS];
    int nlabels = 0;
    int pass;
    size_t pos;
    int lineno;
    uint32_t pc;

    *err_line = 0;
    *too_big = 0;

    for (pass = 0; pass < 2; ++pass) {
        pos = 0;
        lineno = 0;
        pc = 0;

        while (pos < len) {
            char buf[256];
            size_t blen = 0, k;
            char *line, *mn, *arg, *colon;
            int opidx = -1, kind, i;
            uint64_t imm = 0;
            uint32_t target = 0;
            size_t sz = 0;

            lineno++;
            while (pos < len && text[pos] != '\n') {
                if (blen + 1 >= sizeof(buf)) {
                    *err_line = lineno;
                    return 0;
                }
                buf[blen++] = text[pos++];
            }
            if (pos < len) pos++; /* newline */
            buf[blen] = '\0';
            /* strip comments */
            for (k = 0; k < blen; ++k) {
                if (buf[k] == ';' || buf[k] == '#') {
                    buf[k] = '\0';
                    break;
                }
            }
            line = trim(buf);
            if (*line == '\0') continue;

            /* optional label */
            colon = strchr(line, ':');
            if (colon != NULL) {
                *colon = '\0';
                if (!is_ident(line) || strlen(line) >= sizeof(labels[0].name)) {
                    *err_line = lineno;
                    return 0;
                }
                if (pass == 0) {
                    if (nlabels >= VM_MAX_LABELS) {
                        *err_line = lineno;
                        return 0;
                    }
                    strcpy(labels[nlabels].name, line);
                    labels[nlabels].addr = pc;
                    nlabels++;
                }
                line = trim(colon + 1);
                if (*line == '\0') continue;
            }

            /* mnemonic */
            mn = line;
            while (*line != '\0' && *line != ' ' && *line != '\t') line++;
            if (*line != '\0') {
                *line = '\0';
                arg = trim(line + 1);
            } else {
                arg = line;
            }
            if (*arg == '\0') arg = NULL;

            for (i = 0; i < VM_NUM_OPS; ++i) {
                if (strcmp(mn, vm_ops[i].name) == 0) {
                    opidx = i;
                    break;
                }
            }
            if (opidx < 0) {
                *err_line = lineno;
                return 0;
            }
            kind = vm_ops[opidx].operand;

            if (kind == 0) {
                if (arg != NULL) { *err_line = lineno; return 0; }
                sz = 1;
            } else if (kind == 1 || kind == 2) {
                uint64_t limit;
                if (arg == NULL || !parse_u64(arg, &imm)) { *err_line = lineno; return 0; }
                if (vm_ops[opidx].op == OP_PUSH || vm_ops[opidx].op == OP_PUSH16) {
                    limit = 0xFFFFu;
                } else if (kind == 1) {
                    limit = 0xFu; /* load/store index */
                } else {
                    limit = 0xFFFFu;
                }
                if (imm > limit) { *err_line = lineno; return 0; }
                if (vm_ops[opidx].op == OP_PUSH) {
                    sz = (imm <= 0xFFu) ? 2 : 3;
                } else if (vm_ops[opidx].op == OP_PUSH16) {
                    sz = 3;
                } else {
                    sz = (kind == 1) ? 2 : 3;
                }
            } else { /* label16 */
                if (arg == NULL || !is_ident(arg)) { *err_line = lineno; return 0; }
                if (pass == 1) {
                    if (!find_label(labels, nlabels, arg, &target)) {
                        *err_line = lineno;
                        return 0;
                    }
                    if (target > 0xFFFFu) { *err_line = lineno; return 0; }
                }
                sz = 3;
            }

            if (pass == 1) {
                if ((size_t)pc + sz > outcap) {
                    *too_big = 1;
                    *err_line = lineno;
                    return 0;
                }
                out[pc] = (uint8_t)vm_ops[opidx].op;
                if (vm_ops[opidx].op == OP_PUSH) {
                    if (sz == 2) {
                        out[pc + 1] = (uint8_t)imm;
                    } else {
                        out[pc] = (uint8_t)OP_PUSH16;
                        out[pc + 1] = (uint8_t)(imm & 0xFFu);
                        out[pc + 2] = (uint8_t)((imm >> 8) & 0xFFu);
                    }
                } else if (vm_ops[opidx].op == OP_PUSH16) {
                    out[pc + 1] = (uint8_t)(imm & 0xFFu);
                    out[pc + 2] = (uint8_t)((imm >> 8) & 0xFFu);
                } else if (kind == 1) {
                    out[pc + 1] = (uint8_t)imm;
                } else if (kind == 2) {
                    out[pc + 1] = (uint8_t)(imm & 0xFFu);
                    out[pc + 2] = (uint8_t)((imm >> 8) & 0xFFu);
                } else {
                    out[pc + 1] = (uint8_t)(target & 0xFFu);
                    out[pc + 2] = (uint8_t)((target >> 8) & 0xFFu);
                }
            }
            pc += (uint32_t)sz;
            if (pc > 0xFFFFu) {
                *err_line = lineno;
                return 0;
            }
        }
    }
    return (size_t)pc;
}
