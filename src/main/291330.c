#include "common.h"
/* G: 8 */

typedef struct {
    u8 b[0x60];
} Image;
extern void sceGsSetDefLoadImage(Image *, s16, s32, s32, s32, s32, s32, s32);
extern void FlushCache(s32);
extern void sceGsExecLoadImage(Image *, u8 *);
extern void sceGsSyncPath(s32, s32);
extern Image D_01141FD0;
extern Image D_01142030;
extern u8 D_003F9E80[];
extern u8 D_003F9F00[];
extern s32 D_00401A84;
extern s32 D_00401A88;

void func_00291330(void) {
    sceGsSetDefLoadImage(&D_01141FD0, D_00401A84, 1, 0x14, 0, 0, 0x10, 0xC);
    FlushCache(0);
    sceGsExecLoadImage(&D_01141FD0, D_003F9E80);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(&D_01142030, D_00401A88, 1, 2, 0, 0, 8, 2);
    FlushCache(0);
    sceGsExecLoadImage(&D_01142030, D_003F9F00);
    sceGsSyncPath(0, 0);
}

extern s32 D_00401A80;
extern s32 func_00291150(s32, s32, s32);

void func_002913E8(s32 a, s32 b) {
    D_00401A80 = func_00291150(D_00401A80, a, b);
}
