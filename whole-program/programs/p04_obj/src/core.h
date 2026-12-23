#ifndef OBJ_CORE_H
#define OBJ_CORE_H

#include <stdint.h>

#define OBJ_MAX_DEVICES 64

typedef struct obj_device obj_device;
typedef struct obj_registry obj_registry;

typedef struct obj_vt {
    const char *kind;
    int64_t (*step)(obj_device *self, int64_t x);
    void (*reset)(obj_device *self);
    void (*destroy)(obj_device *self, obj_registry *reg);
} obj_vt;

struct obj_device {
    const obj_vt *vt;
    uint32_t refs;
    void *state;
};

struct obj_registry {
    obj_device *slots[OBJ_MAX_DEVICES];
    uint32_t live;
};

void obj_registry_init(obj_registry *r);
obj_device *obj_new_scale(int64_t k);
obj_device *obj_new_offset(int64_t k);
obj_device *obj_new_accum(void);
obj_device *obj_new_mix(obj_device *a, obj_device *b);
void obj_retain(obj_device *d);
void obj_release(obj_device *d, obj_registry *reg);
int64_t obj_step(obj_device *d, int64_t x);
void obj_reset(obj_device *d);

#endif
