#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod107Load();
extern s32 BtlMod107Command();

void BtlMod107Entry(s32 a0) {
    M(s32, a0, 0x18) = BtlMod107Load;
    M(s32, a0, 0x14) = BtlMod107Command;
    M(s32, a0, 0x1c) = 0;
    M(s32, a0, 0x28) = 19;
    M(s32, a0, 0x2c) = 7;
}
