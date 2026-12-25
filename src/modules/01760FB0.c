#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001008AC[];
extern u8 D_00108100[];

void func_01760FB0(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x14);
    (*(s32 (**)(s32))D_001008AC)((v4 + 0x168));
    (*(s32 (**)(s32))D_00108100)(M(s32, v4, 0x440));
    (*(s32 (**)(s32))D_00108100)(M(s32, a0, 0x14));
}
