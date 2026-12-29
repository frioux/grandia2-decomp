#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s32 id;
    u8 pad4[0x7C];
    Vec3 pos;
    Vec3 unk8C;
    u8 pad98[0x28];
    s32 unkC0;
    u8 padC4[4];
    f32 unkC8;
} Unk12E220;

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk16F098;

extern Unk16F098 fxFailLabels[];
extern s32 SePlay(s32, Vec3 *);
extern void BtlUnitSetState(Unk12E220 *, s32);

void FxFailLabelShow(Unk12E220 *p, f32 value) {
    fxFailLabels[p->id].unk0 = 0;
    SePlay(0x12, &p->pos);
    p->unkC8 = value;
    p->unkC0 = 1;
    p->unk8C = p->pos;
    BtlUnitSetState(p, 0x80);
}
