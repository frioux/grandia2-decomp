#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod108Load();
extern s32 BtlMod108Command();

void BtlMod108Entry(s32 a0) {
    M(s32, a0, 0x18) = BtlMod108Load;
    M(s32, a0, 0x14) = BtlMod108Command;
    M(s32, a0, 0x1c) = 0;
    M(s32, a0, 0x28) = 28;
    M(s32, a0, 0x2c) = 0;
}
