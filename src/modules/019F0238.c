#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { u8 b[60]; } Block60;

extern u8 D_001080FC[];
extern u8 D_0010810C[];
extern u8 D_00108110[];
extern u8 D_0010824C[];
extern u8 D_00108378[];
extern u8 D_00108388[];
extern u8 D_00108398[];
extern s32 func_019F0AF8();
extern s32 func_019F0CD8();
extern s32 func_019F0DE8();
extern s32 func_019F38B8();
extern s32 func_019F3A40();

void func_019F0238(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0xf0) = func_019F0AF8;
    M(s32, a0, 0xf4) = func_019F0CD8;
    M(s32, a0, 0xf8) = func_019F0DE8;
    *(s32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)D_00108398))[*(s32 *)a0]) = func_019F38B8;
    M(s32, a0, 0xfc) = func_019F3A40;
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 2);
    M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 32);
    *(s32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)D_00108378))[*(s32 *)a0]) = 32;
    M(s32, a0, 0x11c) = (*(s32 (**)(s32))D_001080FC)(0x1080);
    v4 = M(s32, a0, 0x11c);
    *(s32 *)v4 = 0;
    M(s32, v4, 0xc) = 0;
    M(s32, v4, 0x14) = 0;
    M(s32, v4, 0x18) = 0;
    if (!(*(s32 (**)(s32, s32, s32))D_0010824C)(6, 148, *(s32 *)(*(s32 *)D_00108388))) return;
    vC = 0;
    while (vC < 4) {
        v8 = (*(s32 (**)(s32, s32))D_0010810C)(*(s32 *)(*(s32 *)D_00108388), vC);
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 28) = *(Block60 *)v8;
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 88) = ((Block60 *)v8)[1];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 148) = ((Block60 *)v8)[2];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 208) = ((Block60 *)v8)[3];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x10c) = ((Block60 *)v8)[4];
        vC = (vC + 1);
    }
    vC = 0;
    while (vC < 4) {
        v8 = (*(s32 (**)(s32, s32))D_0010810C)(*(s32 *)(*(s32 *)D_00108388), (vC + 4));
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x4cc) = *(Block60 *)v8;
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x508) = ((Block60 *)v8)[1];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x544) = ((Block60 *)v8)[2];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x580) = ((Block60 *)v8)[3];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x5bc) = ((Block60 *)v8)[4];
        vC = (vC + 1);
    }
    M(s32, v4, 0x97c) = (*(s32 (**)(s32, s32))D_00108110)(*(s32 *)(*(s32 *)D_00108388), 10);
    v8 = (v4 + 0x980);
    vC = 0;
    while (vC < 64) {
        *(s32 *)v8 = 0;
        vC = (vC + 1);
        v8 = (v8 + 28);
    }
}
