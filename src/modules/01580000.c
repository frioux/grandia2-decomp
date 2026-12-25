#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern u8 D_0010818C[];
extern s32 func_015807A0();

s32 func_01580000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(0x950);
    v4 = M(s32, a0, 0x14);
    (*(s32 (**)(s32, s32, s32))D_0010818C)(v4, 0x254, 0);
    return func_015807A0;
}
