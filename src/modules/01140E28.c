#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100478[];
extern u8 D_00100490[];
extern u8 D_001080E4[];

void func_01140E28(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    if (!(*(s32 (**)(s32, s32))D_001080E4)(((*(s32 *)v4) + 8), 0)) {
        (*(s32 (**)(s32))D_00100478)(*(s32 *)v4);
    } else {
        (*(s32 (**)(s32))D_00100490)(*(s32 *)v4);
    }
}
