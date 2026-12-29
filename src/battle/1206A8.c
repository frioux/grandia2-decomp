#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0xC];
    f32 unk38;
    u8 pad3C[0x44];
    Vec3 pos;
    u8 pad8C[0x18];
    s32 unkA4;
    s32 unkA8;
    s32 unkAC;
} Unk1206A8;

typedef struct {
    f32 unk0;
    Unk1206A8 *owner;
    s32 unk8;
    f32 unkC;
    Vec3 pos;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 state;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
} Unk16D6E8;

extern Unk16D6E8 fxAfterimageSnap;

void FxAfterimageSnapshot(Unk1206A8 *p, s32 mode, f32 a, f32 b, f32 c) {
    Unk16D6E8 *s = &fxAfterimageSnap;

    fxAfterimageSnap.unk0 = 1.0f;
    s->unk8 = p->unk28;
    s->unkC = p->unk38;
    s->owner = p;
    s->pos = p->pos;
    s->unk1C = p->unkA4;
    s->unk20 = p->unkA8;
    s->unk24 = p->unkAC;
    if (mode == 0) {
        s->state = 3;
    } else if (a > 1.0f || b > 1.0f || c > 1.0f) {
        s->state = 0;
    } else {
        s->state = 1;
    }
    s->unk2C = a;
    s->unk30 = b;
    s->unk34 = c;
}
