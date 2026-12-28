#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { u8 b[60]; } Block60;

extern u8 D_001080FC[];
extern u8 D_0010810C[];
extern u8 D_0010824C[];
extern u8 D_00108378[];
extern u8 D_0010837C[];
extern u8 D_00108388[];
extern s32 func_019A0948();
extern s32 func_019A0B18();
extern s32 func_019A0BE8();

void func_019A00F8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0xf0) = func_019A0948;
    M(s32, a0, 0xf4) = func_019A0B18;
    M(s32, a0, 0xf8) = func_019A0BE8;
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 2);
    M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 32);
    *(s32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)D_00108378))[*(s32 *)a0]) = 32;
    M(s32, a0, 0x11c) = (*(s32 (**)(s32))D_001080FC)(0x604);
    v4 = M(s32, a0, 0x11c);
    *(s32 *)v4 = 0;
    M(s32, v4, 0xc) = 0;
    M(s32, v4, 0x20) = 0;
    M(s32, v4, 0x24) = 0;
    if (!(*(s32 (**)(s32, s32, s32))D_0010824C)(6, 106, *(s32 *)(*(s32 *)D_00108388))) return;
    vC = 0;
    while (vC < 2) {
        v8 = (*(s32 (**)(s32, s32))D_0010810C)(*(s32 *)(*(s32 *)D_00108388), (vC + (*(s32 *)(*(s32 *)D_0010837C) ? 10 : 0)));
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 40) = *(Block60 *)v8;
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 100) = ((Block60 *)v8)[1];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 160) = ((Block60 *)v8)[2];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 220) = ((Block60 *)v8)[3];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x118) = ((Block60 *)v8)[4];
        vC = (vC + 1);
    }
    vC = 0;
    while (vC < 3) {
        v8 = (*(s32 (**)(s32, s32))D_0010810C)(*(s32 *)(*(s32 *)D_00108388), (!(*(s32 *)(*(s32 *)D_0010837C)) ? (vC + 2) : (vC + 12)));
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x280) = *(Block60 *)v8;
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x2bc) = ((Block60 *)v8)[1];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x2f8) = ((Block60 *)v8)[2];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x334) = ((Block60 *)v8)[3];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x370) = ((Block60 *)v8)[4];
        vC = (vC + 1);
    }
}
