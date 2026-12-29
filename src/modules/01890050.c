#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_01890050(s32 a0) {
    M(s32, a0, 0x11c) = M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x11c);
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 6);
    M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 32);
    M(s32, a0, 0x4) = 4;
}
