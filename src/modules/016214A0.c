#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010818C[];
extern u8 D_001082F8[];

void func_016214A0(s32 a0, s32 a1) {
    s32 pad8;
    s32 vC;
    s32 v10;
    (*(s32 (**)(s32, s32, s32))D_0010818C)(a0, 0x32f, 0);
    M(s32, a0, 0x114) = ((*(s32 *)D_001082F8) + ((M(s32, M(s32, a1, 0x18), 0x58)) * 0x254));
    v10 = (a0 + 0xcbc);
    vC = (a0 + 0x1bc);
    while (((u32)vC < v10)) {
        *(s32 *)vC = -1;
        vC = (vC + 44);
    }
}
