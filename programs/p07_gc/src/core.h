#ifndef GC_CORE_H
#define GC_CORE_H

#include <stdint.h>

#define GC_MAX_ROOTS 256
#define GC_MAX_OBJS  512
#define GC_MAX_CHILD 12

void gc_init(void);

/* Allocate an object with nchild child slots and install it as roots[slot].
 * Returns 1 ok, 0 bad args, -1 out of memory. */
int gc_alloc(int slot, int nchild, uint64_t *out_id);

/* Returns 1 ok, 0 no such root. */
int gc_set(int slot, uint32_t value);
int gc_get(int slot, uint32_t *value);

/* link roots[slot].child[idx] = roots[target] (target == -1 clears).
 * Returns 1 ok, 0 bad slot, -1 bad idx, -2 bad target. */
int gc_link(int slot, int idx, int target);

/* Returns 1 ok, 0 no such root. Clears roots[slot]. */
int gc_drop(int slot);

void gc_collect(uint32_t *marked, uint32_t *freed);
void gc_stat(uint32_t *live, uint64_t *bytes, uint64_t *barriers);

#endif
