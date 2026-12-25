#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010818C[];
extern u8 D_001082F8[];

void func_01640E90(s32 a0, s32 a1) {
    s32 pad8;
    s32 vC;
    vC = ((*(s32 *)D_001082F8) + ((M(s32, M(s32, a1, 0x18), 0x58)) * 0x254));
    (*(s32 (**)(s32, s32, s32))D_0010818C)(a0, 0x322, 0);
    M(s32, a0, 0x78) = vC;
    if (M(s32, M(s32, a1, 0x18), 0x58) >= 4) {
        M(s32, a0, 0xc84) = *(s32 *)(M(s32, vC, 0x120));
        return;
    }
    M(s32, a0, 0xc84) = 0;
}
