#ifndef SCHED_CORE_H
#define SCHED_CORE_H

#define SCHED_MAX_TASKS 32

/* Add a task. Returns 1 ok, 0 invalid arguments, -1 registry full. */
int sched_add(const char *name, int prio, int burst, int sleep_every, int sleep_for);

/* Run all tasks on fibers. Returns 1 ok, 0 on fiber/memory failure. */
int sched_run(void);

#endif
