#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010077C[];
extern u8 D_00100A18[];
extern u8 D_00100A20[];
extern u8 D_001080FC[];
extern u8 D_0010810C[];
extern u8 D_0010824C[];
extern u8 D_00108388[];

void func_019F0068(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x30];
    v4 = M(s32, a0, 0x24) = (*(s32 (**)(s32))D_001080FC)(20);
    if (!((*(s32 (**)(s32, s32, s32))D_0010824C)(6, 139, *(s32 *)(*(s32 *)D_00108388)))) return;
    v10 = ((u8 *)v20);
    vC = v4;
    v8 = 0;
    while (v8 <= 0) {
        (*(s32 (**)(s32, s32, s32, s32, s32))D_00100A18)(v10, (*(s32 (**)(s32, s32))D_0010810C)(*(s32 *)(*(s32 *)D_00108388), v8), 0, 0, 0);
        (*(s32 (**)(s32, s32, s32, s32))D_00100A20)(vC, v10, 0, 0x40000000);
        v8 = (v8 + 1);
        vC = (vC + 12);
        v10 = (v10 + 44);
    }
    M(s32, v4, 0xc) = v4;
    M(s32, v4, 0x10) = 1;
    (*(s32 (**)(s32))D_0010077C)((v4 + 12));
}
