#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} Unk10F748Sub;

typedef struct {
    u32 flags;
    u8 pad4[4];
    f32 x, y, z;
    u8 pad14[4];
    s32 unk18;
    u8 pad1C[4];
    f32 sx, sy, sz;
    Unk10F748Sub *sub;
} Unk10F748;

typedef struct {
    u8 pad0[0x14];
    f32 t;
    s32 unk18;
    s32 unk1C;
    f32 x, y, z;
} Unk16D2C8;

extern Unk10F748 *D_0016D4E0;
extern Unk10F748 *D_0016D4E4;

void func_00120298(Unk16D2C8 *e) {
    f32 t = e->t;
    f32 inv;
    f32 half;
    Unk10F748 *o;

    if (t > 0.0f) {
        inv = 2.0f - t * t;
        half = t / inv * 0.5f;
        (*(s32 (**)(Unk10F748 *))0x100A14)(D_0016D4E4);
        o = D_0016D4E0;
        o->x = e->x;
        o->unk18 = e->unk18;
        o->y = e->y;
        o->z = e->z;
        o->sz = inv;
        o->sy = inv;
        o->sx = inv;
        (*(s32 (**)(f32, f32, f32))0x10334C)(half, half, half);
        (*(void (**)(s32))0x103364)(0);
        (*(void (**)(void))0x103370)();
        (*(void (**)(Unk10F748 *))0x103304)(D_0016D4E0);
    }
}
