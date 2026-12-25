#include "common.h"

extern char D_003FC610[];
extern void func_002A6A80(char *);

void njInitCacheTextureBuffer(void) {
    func_002A6A80(D_003FC610);
}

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
    c->a.x = c->a.y = c->a.z = 0.0f;
    c->b.x = c->b.y = 0.0f;
    c->b.z = -1.0f;
    c->unk18 = 0;
    c->fov = 0x2AAA;
    c->unk20 = -1.0f;
    c->unk24 = -60000.0f;
    c->unk28 = 1.0f;
    c->c.z = c->c.y = c->c.x = 0.0f;
    c->unk38 = 1.0f;
    c->unk3C = 0.0f;
}
