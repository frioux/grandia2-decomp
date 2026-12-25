#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_010D0050();
extern s32 func_010D0088();

void func_010D0000(s32 a0) {
    M(s32, a0, 0x18) = 0;
    M(s32, a0, 0x1c) = func_010D0050;
    M(s32, a0, 0x14) = func_010D0088;
}
