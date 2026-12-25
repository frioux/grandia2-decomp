#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_011B00A0(s32 a0) {
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 10);
}
