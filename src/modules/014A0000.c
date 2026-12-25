#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern u8 D_014A3D30[];
extern s32 func_014A03A0();

s32 func_014A0000(s32 a0) {
    s32 v4;
    *(s32 *)D_014A3D30 = a0;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(72);
    v4 = M(s32, a0, 0x14);
    return func_014A03A0;
}
