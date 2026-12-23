#include "core.h"

#include <string.h>

typedef struct gc_obj {
    uint64_t id;
    uint32_t value;
    uint8_t in_use;
    uint8_t mark;
    uint8_t nchild;
    uint8_t sizeclass;
    struct gc_obj *child[GC_MAX_CHILD];
} gc_obj;

static const uint64_t gc_class_bytes[3] = { 32, 64, 128 };

static gc_obj g_heap[GC_MAX_OBJS];
static gc_obj *g_roots[GC_MAX_ROOTS];
static uint32_t g_live_objs;
static uint64_t g_live_bytes;
static uint64_t g_barriers;
static uint64_t g_next_id;

void gc_init(void)
{
    memset(g_heap, 0, sizeof(g_heap));
    memset(g_roots, 0, sizeof(g_roots));
    g_live_objs = 0;
    g_live_bytes = 0;
    g_barriers = 0;
    g_next_id = 0;
}

int gc_alloc(int slot, int nchild, uint64_t *out_id)
{
    int i;
    gc_obj *o;

    if (slot < 0 || slot >= GC_MAX_ROOTS || nchild < 0 || nchild > GC_MAX_CHILD) {
        return 0;
    }
    for (i = 0; i < GC_MAX_OBJS; ++i) {
        if (!g_heap[i].in_use) {
            break;
        }
    }
    if (i == GC_MAX_OBJS) {
        return -1;
    }
    o = &g_heap[i];
    memset(o, 0, sizeof(*o));
    o->in_use = 1;
    o->nchild = (uint8_t)nchild;
    o->sizeclass = (uint8_t)((nchild <= 2) ? 0 : ((nchild <= 6) ? 1 : 2));
    o->id = ++g_next_id;
    g_live_objs++;
    g_live_bytes += gc_class_bytes[o->sizeclass];
    g_roots[slot] = o;
    if (out_id != NULL) {
        *out_id = o->id;
    }
    return 1;
}

int gc_set(int slot, uint32_t value)
{
    if (slot < 0 || slot >= GC_MAX_ROOTS || g_roots[slot] == NULL) {
        return 0;
    }
    g_roots[slot]->value = value;
    return 1;
}

int gc_get(int slot, uint32_t *value)
{
    if (slot < 0 || slot >= GC_MAX_ROOTS || g_roots[slot] == NULL) {
        return 0;
    }
    *value = g_roots[slot]->value;
    return 1;
}

int gc_link(int slot, int idx, int target)
{
    gc_obj *o;

    if (slot < 0 || slot >= GC_MAX_ROOTS || g_roots[slot] == NULL) {
        return 0;
    }
    o = g_roots[slot];
    if (idx < 0 || idx >= (int)o->nchild) {
        return -1;
    }
    if (target == -1) {
        o->child[idx] = NULL;
        g_barriers++;
        return 1;
    }
    if (target < 0 || target >= GC_MAX_ROOTS || g_roots[target] == NULL) {
        return -2;
    }
    o->child[idx] = g_roots[target];
    g_barriers++;
    return 1;
}

int gc_drop(int slot)
{
    if (slot < 0 || slot >= GC_MAX_ROOTS || g_roots[slot] == NULL) {
        return 0;
    }
    g_roots[slot] = NULL;
    return 1;
}

void gc_collect(uint32_t *marked, uint32_t *freed)
{
    gc_obj *stack[GC_MAX_OBJS];
    uint32_t sp = 0;
    uint32_t nmarked = 0, nfreed = 0;
    int i, k;

    for (i = 0; i < GC_MAX_ROOTS; ++i) {
        gc_obj *o = g_roots[i];
        if (o != NULL && !o->mark) {
            o->mark = 1;
            stack[sp++] = o;
            nmarked++;
        }
    }
    while (sp > 0) {
        gc_obj *o = stack[--sp];
        for (k = 0; k < (int)o->nchild; ++k) {
            gc_obj *c = o->child[k];
            if (c != NULL && !c->mark) {
                c->mark = 1;
                stack[sp++] = c;
                nmarked++;
            }
        }
    }
    for (i = 0; i < GC_MAX_OBJS; ++i) {
        gc_obj *o = &g_heap[i];
        if (!o->in_use) {
            continue;
        }
        if (o->mark) {
            o->mark = 0;
        } else {
            o->in_use = 0;
            nfreed++;
            g_live_objs--;
            g_live_bytes -= gc_class_bytes[o->sizeclass];
        }
    }
    *marked = nmarked;
    *freed = nfreed;
}

void gc_stat(uint32_t *live, uint64_t *bytes, uint64_t *barriers)
{
    *live = g_live_objs;
    *bytes = g_live_bytes;
    *barriers = g_barriers;
}
