#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod16AUpdate();

s32 FxMod16AEntry(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    s32 pad10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    M(s32, a0, 0x14) = BattleAlloc(36);
    v4 = M(s32, a0, 0x14);
    M(s32, v4, 0x18) = 0;
    M(s32, v4, 0x1c) = 0;
    M(s32, v4, 0x20) = (((s32)((((f32)(syRand())) / 32768.0f) * 16384.0f)) + 0x6000);
    return FxMod16AUpdate;
}
