#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001008AC[];

void func_010A0230(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x24);
    (*(s32 (**)(s32))D_001008AC)((v4 + 12));
}
