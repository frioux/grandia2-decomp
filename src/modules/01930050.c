#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { u8 b[60]; } Block60;

extern u8 D_001080FC[];
extern u8 D_0010810C[];
extern u8 D_00108110[];
extern u8 D_0010824C[];
extern u8 D_0010837C[];
extern u8 D_00108388[];
extern u8 D_00108398[];
extern s32 func_01930908();
extern s32 func_01930AD8();
extern s32 func_01930B98();
extern s32 func_01933680();
extern s32 func_019337B8();

void func_01930050(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0xf0) = func_01930908;
    M(s32, a0, 0xf4) = func_01930AD8;
    M(s32, a0, 0xf8) = func_01930B98;
    *(s32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)D_00108398))[*(s32 *)a0]) = func_01933680;
    M(s32, a0, 0xfc) = func_019337B8;
    M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 32);
    M(s32, a0, 0x11c) = (*(s32 (**)(s32))D_001080FC)(0xae4);
    v4 = M(s32, a0, 0x11c);
    *(s32 *)v4 = 0;
    M(s32, v4, 0xc) = 0;
    M(s32, v4, 0x10) = 0;
    M(s32, v4, 0x18) = 0;
    M(s32, v4, 0x1c) = 0;
    M(s32, v4, 0x14) = 0;
    M(s32, v4, 0xab0) = -1;
    M(f32, v4, 0xab4) = M(f32, v4, 0xac0) = M(f32, v4, 0xacc) = M(f32, v4, 0xad8) = 0.0f;
    if (!(*(s32 (**)(s32, s32, s32))D_0010824C)(6, 66, *(s32 *)(*(s32 *)D_00108388))) return;
    vC = 0;
    while (vC < 6) {
        v8 = (*(s32 (**)(s32, s32))D_0010810C)(*(s32 *)(*(s32 *)D_00108388), (vC + (*(s32 *)(*(s32 *)D_0010837C) ? 10 : 0)));
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 32) = *(Block60 *)v8;
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 92) = ((Block60 *)v8)[1];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 152) = ((Block60 *)v8)[2];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 212) = ((Block60 *)v8)[3];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x110) = ((Block60 *)v8)[4];
        vC = (vC + 1);
    }
    vC = 0;
    while (vC < 3) {
        v8 = (*(s32 (**)(s32, s32))D_0010810C)(*(s32 *)(*(s32 *)D_00108388), (!(*(s32 *)(*(s32 *)D_0010837C)) ? (vC + 6) : (vC + 16)));
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x728) = *(Block60 *)v8;
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x764) = ((Block60 *)v8)[1];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x7a0) = ((Block60 *)v8)[2];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x7dc) = ((Block60 *)v8)[3];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x818) = ((Block60 *)v8)[4];
        vC = (vC + 1);
    }
    M(s32, v4, 0xaac) = (*(s32 (**)(s32, s32))D_00108110)(*(s32 *)(*(s32 *)D_00108388), 20);
}
