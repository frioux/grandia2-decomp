#include "common.h"
#include "slots.h"

extern s32 btlStartMode;
extern void *btlTextureMemory;
extern void *btlEggSpells;
extern void *btlChrSkills;
extern s32 btlWorkBuffer;
extern s32 btlVblankCount;
extern s32 btlAbortStatus;
extern s32 btlFogPending;
extern void *btlMatrixStack;
extern void *btl3dWork;
extern void *D_0016C318;
extern char D_00166210[];
extern void BtlVblankHandler(void);
extern void BtlFogApply(void);
extern void BtlGraphicsInit(void);
extern void ExportTableInit(void);
extern void func_00144880(void);
extern void BtlSetupLoad(void);
extern void BtlLoad(void);

void BtlSystemInit(void) {
    if (btlStartMode == 0) {
        ((void (*)(void))*(s32 *)njStopDisplaySlot)();
        btl3dWork = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x100000);
        ((void (*)(void *, s32))*(s32 *)njInit3DSlot)(btl3dWork, 0x4000);
        btlTextureMemory = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x4400);
        ((void (*)(void *, s32))*(s32 *)njInitTextureSlot)(btlTextureMemory, 0x100);
        ((void (*)(s32, s32))*(s32 *)func_0025E278_2Slot)(0x100, 6);
        BtlGraphicsInit();
    }
    btlMatrixStack = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x2000);
    ((void (*)(void *, s32, s32))*(s32 *)njInitMatrixSlot)(btlMatrixStack, 0x80, 0);
    D_0016C318 = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x1800);
    ((void (*)(void *))*(s32 *)func_002595A0Slot)(D_0016C318);
    if (btlStartMode == 0) {
        btlChrSkills = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x150);
        btlEggSpells = ((s32 *(*)(s32))*(s32 *)memAllocSlot)(0x318);
    }
    btlVblankCount = 0;
    ((void (*)(void (*)(void)))*(s32 *)njSetVSyncFunctionSlot)(BtlVblankHandler);
    btlFogPending = 0;
    ((void (*)(void (*)(void)))*(s32 *)thSetDrawFrameCallbackSlot)(BtlFogApply);
    ((void (*)(s32, s32))*(s32 *)func_002510C0_4Slot)(0x1E, 0xC);
    ExportTableInit();
    btlAbortStatus = 0;
    func_00144880();
    if (btlAbortStatus < 0) {
        btlAbortStatus = -2;
        return;
    }
    ((s32 (*)(char *))*(s32 *)gdFsChangeDirSlot)(D_00166210);
    btlWorkBuffer = 0;
    BtlSetupLoad();
    if (btlAbortStatus < 0) {
        btlAbortStatus = -2;
        return;
    }
    BtlLoad();
}
