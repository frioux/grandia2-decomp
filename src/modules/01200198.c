#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_012008A0();
extern s32 func_01200D90();

void func_01200198(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x11c) = func_0010F410(60);
    *(s32 *)v4 = 0;
    M(s32, a0, 0xf4) = func_012008A0;
    M(s32, a0, 0xfc) = func_01200D90;
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 8);
}
