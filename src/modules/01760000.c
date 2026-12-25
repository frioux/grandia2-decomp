#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern s32 func_01761038();

s32 func_01760000(s32 a0) {
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(0x448);
    return func_01761038;
}
