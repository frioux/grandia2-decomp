#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod106Load();
extern s32 BtlMod106Command();

void BtlMod106Entry(s32 a0) {
    M(s32, a0, 0x18) = BtlMod106Load;
    M(s32, a0, 0x14) = BtlMod106Command;
    M(s32, a0, 0x1c) = 0;
    M(s32, a0, 0x28) = 25;
    M(s32, a0, 0x2c) = 32;
}
