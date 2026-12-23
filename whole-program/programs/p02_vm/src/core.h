#ifndef VM_CORE_H
#define VM_CORE_H

#include <stddef.h>
#include <stdint.h>

enum {
    OP_HALT = 0, OP_PUSH = 1, OP_PUSH16 = 2, OP_DUP = 3, OP_DROP = 4,
    OP_ADD = 5, OP_SUB = 6, OP_MUL = 7, OP_DIV = 8, OP_MOD = 9, OP_NEG = 10,
    OP_AND = 11, OP_OR = 12, OP_XOR = 13, OP_SHL = 14, OP_SHR = 15, OP_NOT = 16,
    OP_LT = 17, OP_EQ = 18, OP_JMP = 19, OP_JZ = 20, OP_JNZ = 21,
    OP_LOAD = 22, OP_STORE = 23, OP_PRINT = 24, OP_CALL = 25, OP_RET = 26,
    OP_SWAP = 27, OP_OVER = 28, OP_ROT = 29, OP_COUNT = 30
};

enum {
    VM_OK = 0,
    VM_E_IP = 1,
    VM_E_STACK = 2,
    VM_E_DIV = 3,
    VM_E_CALL = 4,
    VM_E_LOCAL = 5,
    VM_E_OP = 6
};

typedef void (*vm_put_fn)(void *user, uint64_t value);

int vm_run(const uint8_t *code, size_t len, vm_put_fn put, void *user);

/* Assemble text into bytecode. Returns length (may be 0 for an empty program).
 * On error returns 0, sets *err_line (1-based) and sets *too_big if the
 * output buffer was exceeded. */
size_t vm_assemble(const char *text, size_t len, uint8_t *out, size_t outcap,
                   int *err_line, int *too_big);

#endif
