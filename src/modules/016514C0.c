#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010818C[];
extern u8 D_001082F8[];

void func_016514C0(s32 a0, s32 a1) {
    (*(s32 (**)(s32, s32, s32))D_0010818C)(a0, 104, 0);
    M(s32, a0, 0xd0) = ((*(s32 *)D_001082F8) + ((M(s32, M(s32, a1, 0x18), 0x58)) * 0x254));
}
