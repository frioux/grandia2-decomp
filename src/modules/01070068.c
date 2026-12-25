#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001081C0[];

void func_01070068(s32 a0) {
    (*(s32 (**)(s32, s32))D_001081C0)(M(s32, a0, 0x8), 31);
    (*(s32 (**)(s32, s32))D_001081C0)(M(s32, a0, 0x8), 7);
    (*(s32 (**)(s32, s32))D_001081C0)(M(s32, a0, 0x8), 26);
    (*(s32 (**)(s32, s32))D_001081C0)(M(s32, a0, 0x8), 18);
}
