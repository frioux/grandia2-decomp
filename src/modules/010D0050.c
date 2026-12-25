#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_010D0050(s32 a0) {
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 8);
}
