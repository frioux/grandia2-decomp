#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 volume;
    u8 pad4[4];
    f32 unk8;
    u8 padC[4];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    u8 pad20[0x1C];
    Vec3 unk3C;
} Unk164B50;

extern Unk164B50 D_00164B50;
extern f32 D_0016D724;

void func_00121B90(s32 mode) {
    Unk164B50 *c = &D_00164B50;
    Vec3 v;

    (*(void (**)(f32, f32, f32))0x1004DC)(c->unk14, c->unk18, c->unk1C);
    if (mode == 1) {
        (*(void (**)(f32, f32))0x1004E0)(c->unk10 * D_00164B50.volume, c->unk8);
    } else {
        (*(void (**)(f32, f32))0x1004E0)(c->unk10 * D_00164B50.volume * D_0016D724, c->unk8);
    }
    (*(s32 (**)(s32, Vec3 *, Vec3 *))0x100428)(0, &c->unk3C, &v);
    (*(void (**)(f32, f32, f32))0x1004D8)(v.x, v.y, v.z);
}
