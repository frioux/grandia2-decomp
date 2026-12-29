#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod102Load();
extern s32 BtlMod102Command();

void BtlMod102Entry(s32 a0) {
    M(s32, a0, 0x18) = BtlMod102Load;
    M(s32, a0, 0x14) = BtlMod102Command;
    M(s32, a0, 0x1c) = 0;
    M(s32, a0, 0x28) = 39;
    M(s32, a0, 0x2c) = 0;
}
