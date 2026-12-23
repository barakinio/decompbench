#include "core.h"
#include "plat_win.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#define SCHED_PRIOS 8
#define SCHED_QCAP 64
#define SCHED_HEAP_CAP 256

typedef struct {
    char name[16];
    int prio;
    int burst;
    int sleep_every;
    int sleep_for;
    int finished;
    int want_sleep;
    plat_fiber *fiber;
} sched_task;

typedef struct {
    uint64_t wake;
    uint64_t seq;
    int task;
} timer_node;

typedef struct {
    sched_task tasks[SCHED_MAX_TASKS];
    int ntasks;

    int q[SCHED_PRIOS][SCHED_QCAP];
    int qhead[SCHED_PRIOS];
    int qtail[SCHED_PRIOS];
    int qcount[SCHED_PRIOS];

    timer_node heap[SCHED_HEAP_CAP];
    int heap_n;

    uint64_t tick;
    uint64_t seq;
    plat_fiber *self;
} sched_state;

static sched_state S;

static void q_push(int p, int ti)
{
    int t = S.qtail[p];
    S.q[p][t] = ti;
    S.qtail[p] = (t + 1) % SCHED_QCAP;
    S.qcount[p]++;
}

static int q_pop(int p)
{
    int h = S.qhead[p];
    int ti = S.q[p][h];
    S.qhead[p] = (h + 1) % SCHED_QCAP;
    S.qcount[p]--;
    return ti;
}

static int heap_less(const timer_node *a, const timer_node *b)
{
    if (a->wake != b->wake) return a->wake < b->wake;
    return a->seq < b->seq;
}

static void heap_push(uint64_t wake, uint64_t seq, int task)
{
    int i = S.heap_n++;
    timer_node n;
    n.wake = wake;
    n.seq = seq;
    n.task = task;
    S.heap[i] = n;

    while (i > 0) {
        int p = (i - 1) / 2;
        if (!heap_less(&S.heap[i], &S.heap[p])) {
            break;
        }
        {
            timer_node tmp = S.heap[i];
            S.heap[i] = S.heap[p];
            S.heap[p] = tmp;
        }
        i = p;
    }
}

static timer_node heap_pop(void)
{
    timer_node top = S.heap[0];
    int n = --S.heap_n;
    S.heap[0] = S.heap[n];

    {
        int i = 0;
        for (;;) {
            int l = 2 * i + 1, r = 2 * i + 2, m = i;
            if (l < n && heap_less(&S.heap[l], &S.heap[m])) m = l;
            if (r < n && heap_less(&S.heap[r], &S.heap[m])) m = r;
            if (m == i) break;
            {
                timer_node tmp = S.heap[i];
                S.heap[i] = S.heap[m];
                S.heap[m] = tmp;
            }
            i = m;
        }
    }
    return top;
}

static void task_fiber(void *arg)
{
    int idx = (int)(intptr_t)arg;
    sched_task *t = &S.tasks[idx];
    int i;

    for (i = 0; i < t->burst; ++i) {
        int last = (i + 1 == t->burst);
        printf("run %s %d\n", t->name, i);
        if (last) {
            t->finished = 1;
        } else if (t->sleep_every > 0 && ((i + 1) % t->sleep_every) == 0) {
            t->want_sleep = 1;
        }
        plat_switch(S.self);
    }
    for (;;) {
        /* never resumed after the final switch */
    }
}

int sched_add(const char *name, int prio, int burst, int sleep_every, int sleep_for)
{
    size_t n = strlen(name), i;
    sched_task *t;

    if (n == 0 || n >= 16) return 0;
    for (i = 0; i < n; ++i) {
        char c = name[i];
        int ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
              || (c >= '0' && c <= '9') || c == '_';
        if (!ok) return 0;
    }
    if (prio < 0 || prio >= SCHED_PRIOS) return 0;
    if (burst < 1 || burst > 1000) return 0;
    if (sleep_every < 0 || sleep_every > 1000) return 0;
    if (sleep_for < 1 || sleep_for > 1000) return 0;
    if (S.ntasks >= SCHED_MAX_TASKS) return -1;

    t = &S.tasks[S.ntasks];
    memset(t, 0, sizeof(*t));
    memcpy(t->name, name, n + 1);
    t->prio = prio;
    t->burst = burst;
    t->sleep_every = sleep_every;
    t->sleep_for = sleep_for;
    t->fiber = NULL;
    S.ntasks++;
    return 1;
}

int sched_run(void)
{
    int i, p, alive;

    S.self = plat_self();
    if (S.self == NULL) {
        return 0;
    }
    for (p = 0; p < SCHED_PRIOS; ++p) {
        S.qhead[p] = 0;
        S.qtail[p] = 0;
        S.qcount[p] = 0;
    }
    S.heap_n = 0;
    S.tick = 0;
    S.seq = 0;

    for (i = 0; i < S.ntasks; ++i) {
        S.tasks[i].fiber = plat_create(task_fiber, (void *)(intptr_t)i);
        if (S.tasks[i].fiber == NULL) {
            return 0;
        }
        q_push(S.tasks[i].prio, i);
    }

    alive = S.ntasks;
    while (alive > 0) {
        for (;;) {
            timer_node n;
            if (S.heap_n > 0 && S.heap[0].wake <= S.tick) {
                n = heap_pop();
                q_push(S.tasks[n.task].prio, n.task);
            } else {
                break;
            }
        }

        p = -1;
        for (i = SCHED_PRIOS - 1; i >= 0; --i) {
            if (S.qcount[i] > 0) {
                p = i;
                break;
            }
        }
        if (p < 0) {
            if (S.heap_n == 0) {
                break;
            }
            S.tick = S.heap[0].wake;
            continue;
        }

        {
            int ti = q_pop(p);
            sched_task *t = &S.tasks[ti];
            t->want_sleep = 0;
            plat_switch(t->fiber);
            if (t->finished) {
                printf("done %s %" PRIu64 "\n", t->name, S.tick);
                alive--;
            } else if (t->want_sleep) {
                heap_push(S.tick + (uint64_t)t->sleep_for, S.seq++, ti);
            } else {
                q_push(t->prio, ti);
            }
            S.tick++;
        }
    }

    printf("ticks %" PRIu64 "\n", S.tick);
    for (i = 0; i < S.ntasks; ++i) {
        plat_delete(S.tasks[i].fiber);
        S.tasks[i].fiber = NULL;
    }
    return 1;
}
