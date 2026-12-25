#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001008AC[];
extern u8 D_00108100[];

void func_01441A70(s32 a0) {
    (*(s32 (**)(s32))D_001008AC)(M(s32, a0, 0x2fc));
    (*(s32 (**)(s32))D_001008AC)((a0 + 208));
    (*(s32 (**)(s32))D_001008AC)((a0 + 0x258));
    (*(s32 (**)(s32))D_001008AC)((a0 + 0x2f0));
    (*(s32 (**)(s32))D_00108100)(M(s32, a0, 0x2f8));
    (*(s32 (**)(s32))D_00108100)(M(s32, a0, 0x2fc));
}
