#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001008AC[];
extern u8 D_00108100[];

void func_016C07D0(s32 a0, s32 a1) {
    (*(s32 (**)(s32))D_001008AC)((a1 + 44));
    (*(s32 (**)(s32))D_001008AC)((a1 + 24));
    (*(s32 (**)(s32))D_00108100)(M(s32, a1, 0x8));
    (*(s32 (**)(s32))D_00108100)(a1);
}
