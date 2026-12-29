#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod19ECommand();

void BtlMod19EEntry(s32 a0) {
    M(s32, a0, 0x18) = 0;
    M(s32, a0, 0x1c) = 0;
    M(s32, a0, 0x14) = BtlMod19ECommand;
}
