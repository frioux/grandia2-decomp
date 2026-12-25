#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s32 unk0;
    u8 pad4[0x4C];
    s32 unk50;
    s32 unk54;
    u8 pad58[8];
    s32 flags;
    u8 pad64[0x1C];
    Vec3 unk80;
    Vec3 unk8C;
    u8 pad98[0x44];
    s32 unkDC;
    s32 unkE0;
} Unk11E418;

extern void func_00136A68(s32);
extern void func_0011A2C8(Unk11E418 *, s32);

void func_0011E418(Unk11E418 *p) {
    func_00136A68(p->unk0);
    func_0011A2C8(p, p->unkDC);
    p->unk50 = p->unkE0;
    p->unk8C = p->unk80;
    p->unk54 = 0;
    p->flags &= 0xFFFFFFF7;
}
