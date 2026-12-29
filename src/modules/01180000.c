#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod118Load();
extern s32 func_011800B8();

void BtlMod118Entry(s32 a0) {
    M(s32, a0, 0x18) = BtlMod118Load;
    M(s32, a0, 0x14) = func_011800B8;
    M(s32, a0, 0x1c) = 0;
}
