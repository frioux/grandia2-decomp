#include "common.h"
#include "slots.h"

extern s32 btlStartMode;
extern void *D_00161AB0;
extern void *D_00161AF4;
extern void *D_00161AFC;
extern s32 D_00161878;
extern s32 btlVblankCount;
extern s32 D_00161884;
extern s32 D_0016189C;
extern void *D_0016C310;
extern void *D_0016C314;
extern void *D_0016C318;
extern char D_00166210[];
extern void func_001087F0(void);
extern void func_00108818(void);
extern void func_0010DC80(void);
extern void ExportTableInit(void);
extern void func_00144880(void);
extern void func_00109A80(void);
extern void func_00108AF0(void);

void func_001085E0(void) {
    if (btlStartMode == 0) {
        ((void (*)(void))*(s32 *)njStopDisplaySlot)();
        D_0016C314 = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x100000);
        ((void (*)(void *, s32))*(s32 *)njInit3DSlot)(D_0016C314, 0x4000);
        D_00161AB0 = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x4400);
        ((void (*)(void *, s32))*(s32 *)njInitTextureSlot)(D_00161AB0, 0x100);
        ((void (*)(s32, s32))*(s32 *)func_0025E278_2Slot)(0x100, 6);
        func_0010DC80();
    }
    D_0016C310 = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x2000);
    ((void (*)(void *, s32, s32))*(s32 *)njInitMatrixSlot)(D_0016C310, 0x80, 0);
    D_0016C318 = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x1800);
    ((void (*)(void *))*(s32 *)func_002595A0Slot)(D_0016C318);
    if (btlStartMode == 0) {
        D_00161AFC = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x150);
        D_00161AF4 = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x318);
    }
    btlVblankCount = 0;
    ((void (*)(void (*)(void)))*(s32 *)njSetVSyncFunctionSlot)(func_001087F0);
    D_0016189C = 0;
    ((void (*)(void (*)(void)))*(s32 *)thSetDrawFrameCallbackSlot)(func_00108818);
    ((void (*)(s32, s32))*(s32 *)func_002510C0_4Slot)(0x1E, 0xC);
    ExportTableInit();
    D_00161884 = 0;
    func_00144880();
    if (D_00161884 < 0) {
        D_00161884 = -2;
        return;
    }
    ((s32 (*)(char *))*(s32 *)gdFsChangeDirSlot)(D_00166210);
    D_00161878 = 0;
    func_00109A80();
    if (D_00161884 < 0) {
        D_00161884 = -2;
        return;
    }
    func_00108AF0();
}
