#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod103Load();
extern s32 BtlMod103Init();
extern s32 BtlMod103Command();

void BtlMod103Entry(s32 a0) {
    M(s32, a0, 0x18) = BtlMod103Load;
    M(s32, a0, 0x14) = BtlMod103Command;
    M(s32, a0, 0x1c) = BtlMod103Init;
    M(s32, a0, 0x28) = 24;
    M(s32, a0, 0x2c) = 25;
}
