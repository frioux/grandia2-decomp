#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { u8 b[60]; } Block60;

extern u8 D_001080FC[];
extern u8 D_0010810C[];
extern u8 D_0010824C[];
extern u8 D_00108378[];
extern u8 D_00108388[];
extern s32 func_019004D8();
extern s32 func_019006A8();
extern s32 func_01900778();

void func_01900050(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0xf0) = func_019004D8;
    M(s32, a0, 0xf4) = func_019006A8;
    M(s32, a0, 0xf8) = func_01900778;
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 2);
    M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 32);
    *(s32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)D_00108378))[*(s32 *)a0]) = 32;
    M(s32, a0, 0x11c) = (*(s32 (**)(s32))D_001080FC)(0x4c0);
    v4 = M(s32, a0, 0x11c);
    *(s32 *)v4 = 0;
    M(s32, v4, 0xc) = 0;
    if (!(*(s32 (**)(s32, s32, s32))D_0010824C)(6, 46, *(s32 *)(*(s32 *)D_00108388))) return;
    vC = 0;
    while (vC < 4) {
        v8 = (*(s32 (**)(s32, s32))D_0010810C)(*(s32 *)(*(s32 *)D_00108388), vC);
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 16) = *(Block60 *)v8;
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 76) = ((Block60 *)v8)[1];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 136) = ((Block60 *)v8)[2];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 196) = ((Block60 *)v8)[3];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x100) = ((Block60 *)v8)[4];
        vC = (vC + 1);
    }
}
