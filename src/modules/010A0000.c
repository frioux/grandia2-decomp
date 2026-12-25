#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_010A0068();
extern s32 func_010A0230();
extern s32 func_010A0288();
extern s32 func_010A0368();

void func_010A0000(s32 a0) {
    M(s32, a0, 0x18) = func_010A0068;
    M(s32, a0, 0x20) = func_010A0230;
    M(s32, a0, 0x1c) = func_010A0288;
    M(s32, a0, 0x14) = func_010A0368;
}
