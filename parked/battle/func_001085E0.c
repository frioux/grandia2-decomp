/* Parked: score 365. */
#include "common.h"

extern s32 btlStartMode;
extern void *btlTextureMemory;
extern void *btlEggSpells;
extern void *btlChrSkills;
extern s32 btlWorkBuffer;
extern s32 btlVblankCount;
extern s32 btlAbortStatus;
extern s32 btlFogPending;
extern void *D_0016C310;
extern void *D_0016C314;
extern void *D_0016C318;
extern char D_00166210[];
extern void BtlVblankHandler(void);
extern void BtlFogApply(void);
extern void BtlGraphicsInit(void);
extern void ExportTableInit(void);
extern void func_00144880(void);
extern void func_00109A80(void);
extern void BtlLoad(void);

void BtlSystemInit(void) {
    if (btlStartMode == 0) {
        ((void (*)(void)) (*((s32 *) 0x100A50)))();
        D_0016C314 = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x100000);
        ((void (*)(void *, s32)) (*((s32 *) 0x100704)))(D_0016C314, 0x4000);
        btlTextureMemory = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x4400);
        ((void (*)(void *, s32)) (*((s32 *) 0x100720)))(btlTextureMemory, 0x100);
        ((void (*)(s32, s32)) (*((s32 *) 0x101484)))(0x100, 6);
        BtlGraphicsInit();
    }
    D_0016C310 = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x2000);
    ((void (*)(void *, s32, s32)) (*((s32 *) 0x100710)))(D_0016C310, 0x80, 0);
    D_0016C318 = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x1800);
    ((void (*)(void *)) (*((s32 *) 0x100718)))(D_0016C318);
    if (btlStartMode == 0) {
        btlChrSkills = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x150);
        btlEggSpells = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x318);
    }
    btlVblankCount = 0;
    ((void (*)(void (*)(void))) (*((s32 *) 0x100A3C)))(BtlVblankHandler);
    btlFogPending = 0;
    ((void (*)(void (*)(void))) (*((s32 *) 0x10099C)))(BtlFogApply);
    ((void (*)(s32, s32)) (*((s32 *) 0x103E20)))(0x1E, 0xC);
    ExportTableInit();
    btlAbortStatus = 0;
    func_00144880();
    if (btlAbortStatus >= 0) {
        ((s32 (*)(char *)) (*((s32 *) 0x100300)))(D_00166210);
        btlWorkBuffer = 0;
        func_00109A80();
        if (btlAbortStatus >= 0) {
            BtlLoad();
            return;
        }
    }
    btlAbortStatus = -2;
}
