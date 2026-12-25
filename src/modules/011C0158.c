#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108100[];

void func_011C0158(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    (*(s32 (**)(s32))D_00108100)(M(s32, v4, 0xc));
    (*(s32 (**)(s32))D_00108100)(M(s32, v4, 0x8));
    (*(s32 (**)(s32))D_00108100)(M(s32, v4, 0x4));
    (*(s32 (**)(s32))D_00108100)(M(s32, a0, 0x118));
}
