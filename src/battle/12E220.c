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

extern Unk16F098 D_0016F098[];
extern s32 SePlay(s32, Vec3 *);
extern void func_0011A2C8(Unk12E220 *, s32);

void func_0012E220(Unk12E220 *p, f32 value) {
    D_0016F098[p->id].unk0 = 0;
    SePlay(0x12, &p->pos);
    p->unkC8 = value;
    p->unkC0 = 1;
    p->unk8C = p->pos;
    func_0011A2C8(p, 0x80);
}
