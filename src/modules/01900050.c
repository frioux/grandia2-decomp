#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { u8 b[60]; } Block60;

extern u8 btlUnitTurnRatePtr[];
extern u8 btlWorkBufferPtr[];
extern s32 BtlMod190MotionPre();
extern s32 BtlMod190MotionPost();
extern s32 BtlMod190DrawPre();

void func_01900050(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    M(s32, a0, 0xf0) = BtlMod190MotionPre;
    M(s32, a0, 0xf4) = BtlMod190MotionPost;
    M(s32, a0, 0xf8) = BtlMod190DrawPre;
    M(s32, a0, 0x64) = ((M(s32, a0, 0x64)) | 2);
    M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 32);
    *(s32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)btlUnitTurnRatePtr))[*(s32 *)a0]) = 32;
    M(s32, a0, 0x11c) = BattleAlloc(0x4c0);
    v4 = M(s32, a0, 0x11c);
    *(s32 *)v4 = 0;
    M(s32, v4, 0xc) = 0;
    if (!ArchiveRead(6, 46, *(s32 *)(*(s32 *)btlWorkBufferPtr))) return;
    vC = 0;
    while (vC < 4) {
        v8 = PackEntry(*(s32 *)(*(s32 *)btlWorkBufferPtr), vC);
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 16) = *(Block60 *)v8;
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 76) = ((Block60 *)v8)[1];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 136) = ((Block60 *)v8)[2];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 196) = ((Block60 *)v8)[3];
        M(Block60, (({ register s32 b = v4; b; }) + ({ (vC) * 0x12c; })), 0x100) = ((Block60 *)v8)[4];
        vC = (vC + 1);
    }
}
