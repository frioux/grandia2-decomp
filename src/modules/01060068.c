#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001081C0[];

void func_01060068(s32 a0) {
    (*(s32 (**)(s32, s32))D_001081C0)(M(s32, a0, 0x8), 19);
    (*(s32 (**)(s32, s32))D_001081C0)(M(s32, a0, 0x8), 35);
}
