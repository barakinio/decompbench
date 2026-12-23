#include "plat_win.h"

#include <windows.h>
#include <stdlib.h>

struct plat_fiber {
    LPVOID handle;
    plat_fiber_fn fn;
    void *arg;
    int is_self;
};

static struct plat_fiber g_self;

plat_fiber *plat_self(void)
{
    if (g_self.handle == NULL) {
        g_self.handle = ConvertThreadToFiber(NULL);
        if (g_self.handle == NULL) {
            return NULL;
        }
        g_self.is_self = 1;
    }
    return &g_self;
}

static VOID WINAPI fiber_entry(LPVOID param)
{
    plat_fiber *f = (plat_fiber *)param;
    f->fn(f->arg);
    /* A task fiber must never return; park it if it does. */
    for (;;) {
        SwitchToFiber(g_self.handle);
    }
}

plat_fiber *plat_create(plat_fiber_fn fn, void *arg)
{
    plat_fiber *f = (plat_fiber *)malloc(sizeof(*f));
    if (f == NULL) {
        return NULL;
    }
    f->fn = fn;
    f->arg = arg;
    f->is_self = 0;
    f->handle = CreateFiber(64u * 1024u, fiber_entry, f);
    if (f->handle == NULL) {
        free(f);
        return NULL;
    }
    return f;
}

void plat_switch(plat_fiber *to)
{
    SwitchToFiber(to->handle);
}

void plat_delete(plat_fiber *f)
{
    if (f != NULL && !f->is_self) {
        if (f->handle != NULL) {
            DeleteFiber(f->handle);
        }
        free(f);
    }
}
