#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod114Load();
extern s32 func_011400A0();
extern s32 BtlMod114Command();

void BtlMod114Entry(s32 a0) {
    M(s32, a0, 0x18) = BtlMod114Load;
    M(s32, a0, 0x1c) = func_011400A0;
    M(s32, a0, 0x14) = BtlMod114Command;
}
