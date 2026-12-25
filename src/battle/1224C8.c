#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    u8 pad10[0x2C];
    Vec3 unk3C;
} Unk164B50;

extern Unk164B50 D_00164B50;

void func_001224C8(void) {
    Unk164B50 *c = &D_00164B50;
    Vec3 v;

    (*(void (**)(f32, f32, f32))0x1004DC)(1.0f, 1.0f, 1.0f);
    (*(void (**)(f32, f32))0x1004E0)(0.0f, c->unkC);
    (*(s32 (**)(s32, Vec3 *, Vec3 *))0x100428)(0, &c->unk3C, &v);
    (*(void (**)(f32, f32, f32))0x1004D8)(v.x, v.y, v.z);
}
