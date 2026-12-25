#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec;
typedef struct {
    Vec a;
    Vec b;
    s32 unk18;
    s32 fov;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    Vec c;
    f32 unk38;
    f32 unk3C;
} C;

void func_002594E8(C *c) {
    c->unk3C = 0.0f;
    c->fov = 0x2AAA;
    c->unk20 = -1.0f;
    c->unk24 = -60000.0f;
    c->unk38 = 1.0f;
    c->a.z = 0.0f;
    c->a.y = 0.0f;
    c->a.x = 0.0f;
    c->b.y = 0.0f;
    c->b.x = 0.0f;
    c->b.z = -1.0f;
    c->unk18 = 0;
    c->unk28 = 1.0f;
    c->c.x = 0.0f;
    c->c.y = 0.0f;
    c->c.z = 0.0f;
}

