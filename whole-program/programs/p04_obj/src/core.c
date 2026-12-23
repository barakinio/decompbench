#include "core.h"

#include <stdlib.h>

typedef struct {
    int64_t k;
} obj_const_state;

typedef struct {
    int64_t acc;
} obj_accum_state;

typedef struct {
    obj_device *a;
    obj_device *b;
} obj_mix_state;

static obj_vt vt_scale, vt_offset, vt_accum, vt_mix;

/* ---- scale ---- */

static int64_t scale_step(obj_device *self, int64_t x)
{
    obj_const_state *s = (obj_const_state *)self->state;
    return (int64_t)((uint64_t)x * (uint64_t)s->k);
}

static void const_reset(obj_device *self)
{
    (void)self;
}

static void const_destroy(obj_device *self, obj_registry *reg)
{
    (void)reg;
    free(self->state);
    self->state = NULL;
    free(self);
}

/* ---- offset ---- */

static int64_t offset_step(obj_device *self, int64_t x)
{
    obj_const_state *s = (obj_const_state *)self->state;
    return (int64_t)((uint64_t)x + (uint64_t)s->k);
}

/* ---- accum ---- */

static int64_t accum_step(obj_device *self, int64_t x)
{
    obj_accum_state *s = (obj_accum_state *)self->state;
    s->acc = (int64_t)((uint64_t)s->acc + (uint64_t)x);
    return s->acc;
}

static void accum_reset(obj_device *self)
{
    obj_accum_state *s = (obj_accum_state *)self->state;
    s->acc = 0;
}

/* ---- mix ---- */

static int64_t mix_step(obj_device *self, int64_t x)
{
    obj_mix_state *s = (obj_mix_state *)self->state;
    int64_t ra = s->a->vt->step(s->a, x);
    int64_t rb = s->b->vt->step(s->b, x);
    return (int64_t)((uint64_t)ra + (uint64_t)rb);
}

static void mix_reset(obj_device *self)
{
    obj_mix_state *s = (obj_mix_state *)self->state;
    s->a->vt->reset(s->a);
    s->b->vt->reset(s->b);
}

static void mix_destroy(obj_device *self, obj_registry *reg)
{
    obj_mix_state *s = (obj_mix_state *)self->state;
    obj_release(s->a, reg);
    obj_release(s->b, reg);
    free(self->state);
    self->state = NULL;
    free(self);
}

/* ---- constructors ---- */

static obj_device *obj_alloc(const obj_vt *vt, void *state)
{
    obj_device *d = (obj_device *)malloc(sizeof(*d));
    if (d == NULL) {
        return NULL;
    }
    d->vt = vt;
    d->refs = 1;
    d->state = state;
    return d;
}

obj_device *obj_new_scale(int64_t k)
{
    obj_const_state *s = (obj_const_state *)malloc(sizeof(*s));
    if (s == NULL) return NULL;
    s->k = k;
    vt_scale.kind = "scale";
    vt_scale.step = scale_step;
    vt_scale.reset = const_reset;
    vt_scale.destroy = const_destroy;
    {
        obj_device *d = obj_alloc(&vt_scale, s);
        if (d == NULL) free(s);
        return d;
    }
}

obj_device *obj_new_offset(int64_t k)
{
    obj_const_state *s = (obj_const_state *)malloc(sizeof(*s));
    if (s == NULL) return NULL;
    s->k = k;
    vt_offset.kind = "offset";
    vt_offset.step = offset_step;
    vt_offset.reset = const_reset;
    vt_offset.destroy = const_destroy;
    {
        obj_device *d = obj_alloc(&vt_offset, s);
        if (d == NULL) free(s);
        return d;
    }
}

obj_device *obj_new_accum(void)
{
    obj_accum_state *s = (obj_accum_state *)malloc(sizeof(*s));
    if (s == NULL) return NULL;
    s->acc = 0;
    vt_accum.kind = "accum";
    vt_accum.step = accum_step;
    vt_accum.reset = accum_reset;
    vt_accum.destroy = const_destroy;
    {
        obj_device *d = obj_alloc(&vt_accum, s);
        if (d == NULL) free(s);
        return d;
    }
}

obj_device *obj_new_mix(obj_device *a, obj_device *b)
{
    obj_mix_state *s = (obj_mix_state *)malloc(sizeof(*s));
    if (s == NULL) return NULL;
    s->a = a;
    s->b = b;
    vt_mix.kind = "mix";
    vt_mix.step = mix_step;
    vt_mix.reset = mix_reset;
    vt_mix.destroy = mix_destroy;
    obj_retain(a);
    obj_retain(b);
    {
        obj_device *d = obj_alloc(&vt_mix, s);
        if (d == NULL) {
            obj_release(a, NULL);
            obj_release(b, NULL);
            free(s);
        }
        return d;
    }
}

/* ---- refcount / dispatch ---- */

void obj_registry_init(obj_registry *r)
{
    int i;
    for (i = 0; i < OBJ_MAX_DEVICES; ++i) {
        r->slots[i] = NULL;
    }
    r->live = 0;
}

void obj_retain(obj_device *d)
{
    d->refs++;
    if (d->refs == 0) {
        d->refs = 1; /* saturate on overflow */
    }
}

void obj_release(obj_device *d, obj_registry *reg)
{
    if (d == NULL) {
        return;
    }
    if (d->refs == 0) {
        return;
    }
    d->refs--;
    if (d->refs == 0) {
        if (reg != NULL && reg->live > 0) {
            reg->live--;
        }
        d->vt->destroy(d, reg);
    }
}

int64_t obj_step(obj_device *d, int64_t x)
{
    return d->vt->step(d, x);
}

void obj_reset(obj_device *d)
{
    d->vt->reset(d);
}
