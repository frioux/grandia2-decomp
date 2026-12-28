#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { u8 b[60]; } Block60;

extern u8 D_001080FC[];
extern u8 D_0010810C[];
extern u8 D_0010824C[];
extern u8 D_00108378[];
extern u8 D_0010837C[];
extern u8 D_00108388[];
extern s32 func_018C0548();
extern s32 func_018C0718();
extern s32 func_018C07E8();

void func_018C00A0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0xf0) = func_018C0548;
    M(s32, a0, 0xf4) = func_018C0718;
    M(s32, a0, 0xf8) = func_018C07E8;
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 2);
    M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 32);
    *(s32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)D_00108378))[*(s32 *)a0]) = 32;
    M(s32, a0, 0x11c) = (*(s32 (**)(s32))D_001080FC)(0x4c4);
    v4 = M(s32, a0, 0x11c);
    *(s32 *)v4 = 0;
    M(s32, v4, 0xc) = 0;
    M(s32, v4, 0x10) = 0;
    if (!(*(s32 (**)(s32, s32, s32))D_0010824C)(6, 28, *(s32 *)(*(s32 *)D_00108388))) return;
    vC = 0;
    while (vC < 4) {
        v8 = (*(s32 (**)(s32, s32))D_0010810C)(*(s32 *)(*(s32 *)D_00108388), (vC + (*(s32 *)(*(s32 *)D_0010837C) ? 10 : 0)));
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 20) = *(Block60 *)v8;
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 80) = ((Block60 *)v8)[1];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 140) = ((Block60 *)v8)[2];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 200) = ((Block60 *)v8)[3];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x104) = ((Block60 *)v8)[4];
        vC = (vC + 1);
    }
}
