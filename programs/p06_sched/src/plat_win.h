#ifndef SCHED_PLAT_WIN_H
#define SCHED_PLAT_WIN_H

typedef struct plat_fiber plat_fiber;
typedef void (*plat_fiber_fn)(void *arg);

/* Convert the current thread to a fiber (idempotent) and return its handle. */
plat_fiber *plat_self(void);
/* Create a fiber running fn(arg). Returns NULL on failure. */
plat_fiber *plat_create(plat_fiber_fn fn, void *arg);
/* Switch execution to `to` (the current fiber suspends until switched back). */
void plat_switch(plat_fiber *to);
/* Delete a task fiber (never call on the result of plat_self). */
void plat_delete(plat_fiber *f);

#endif
