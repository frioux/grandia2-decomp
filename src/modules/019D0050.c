#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { u8 b[60]; } Block60;

extern u8 D_001080FC[];
extern u8 D_0010810C[];
extern u8 D_0010824C[];
extern u8 D_00108388[];

void func_019D0050(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 2);
    M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 32);
    M(s32, a0, 0x11c) = (*(s32 (**)(s32))D_001080FC)(0x83c);
    v4 = M(s32, a0, 0x11c);
    *(s32 *)v4 = 0;
    M(s32, v4, 0x4) = 0;
    if (!(*(s32 (**)(s32, s32, s32))D_0010824C)(6, 124, *(s32 *)(*(s32 *)D_00108388))) return;
    vC = 0;
    while (vC < 7) {
        v8 = (*(s32 (**)(s32, s32))D_0010810C)(*(s32 *)(*(s32 *)D_00108388), vC);
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 8) = *(Block60 *)v8;
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 68) = ((Block60 *)v8)[1];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 128) = ((Block60 *)v8)[2];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 188) = ((Block60 *)v8)[3];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 248) = ((Block60 *)v8)[4];
        vC = (vC + 1);
    }
}
