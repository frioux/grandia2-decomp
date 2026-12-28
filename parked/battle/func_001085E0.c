/* Parked: score 365. */
#include "common.h"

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
        ((void (*)(void)) (*((s32 *) 0x100A50)))();
        D_0016C314 = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x100000);
        ((void (*)(void *, s32)) (*((s32 *) 0x100704)))(D_0016C314, 0x4000);
        D_00161AB0 = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x4400);
        ((void (*)(void *, s32)) (*((s32 *) 0x100720)))(D_00161AB0, 0x100);
        ((void (*)(s32, s32)) (*((s32 *) 0x101484)))(0x100, 6);
        func_0010DC80();
    }
    D_0016C310 = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x2000);
    ((void (*)(void *, s32, s32)) (*((s32 *) 0x100710)))(D_0016C310, 0x80, 0);
    D_0016C318 = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x1800);
    ((void (*)(void *)) (*((s32 *) 0x100718)))(D_0016C318);
    if (btlStartMode == 0) {
        D_00161AFC = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x150);
        D_00161AF4 = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x318);
    }
    btlVblankCount = 0;
    ((void (*)(void (*)(void))) (*((s32 *) 0x100A3C)))(func_001087F0);
    D_0016189C = 0;
    ((void (*)(void (*)(void))) (*((s32 *) 0x10099C)))(func_00108818);
    ((void (*)(s32, s32)) (*((s32 *) 0x103E20)))(0x1E, 0xC);
    ExportTableInit();
    D_00161884 = 0;
    func_00144880();
    if (D_00161884 >= 0) {
        ((s32 (*)(char *)) (*((s32 *) 0x100300)))(D_00166210);
        D_00161878 = 0;
        func_00109A80();
        if (D_00161884 >= 0) {
            func_00108AF0();
            return;
        }
    }
    D_00161884 = -2;
}
