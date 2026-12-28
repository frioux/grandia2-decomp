#include "common.h"
/* G: 8 */

typedef struct {
    u8 b[0x60];
} Image;
extern void sceGsSetDefLoadImage(Image *, s16, s32, s32, s32, s32, s32, s32);
extern void FlushCache(s32);
extern void sceGsExecLoadImage(Image *, u8 *);
extern void sceGsSyncPath(s32, s32);
extern Image D_01141510;
extern Image D_01141570;
extern u8 D_003F9680[];
extern u8 D_003F9C80[];
extern s32 D_004018FC;
extern s32 D_00401900;
extern s32 D_00401904;
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;
extern s32 func_0028FE98(s32, s32);
extern s32 func_0028FFC8(s32, s32, s32, s32, s32, u8);

void func_00290110(void) {
    sceGsSetDefLoadImage(&D_01141510, D_004018FC, 2, 0x14, 0, 0, 0x80, 0x18);
    FlushCache(0);
    sceGsExecLoadImage(&D_01141510, D_003F9680);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(&D_01141570, D_00401900, 1, 2, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(&D_01141570, D_003F9C80);
    sceGsSyncPath(0, 0);
}

void func_002901C8(u8 *s, s32 x, s32 y, s32 attr) {
    D_00401904 = func_0028FE98(D_00401904, attr);
    while (*s != 0) {
        D_00401904 = func_0028FFC8(D_00401904, x * dbgCellWidth, y * dbgCellHeight, dbgCellWidth, dbgCellHeight, *s++);
        x++;
    }
}

void func_00290250(s32 p, u8 *s, s32 x, s32 y, s32 attr) {
    p = func_0028FE98(p, attr);
    while (*s != 0) {
        p = func_0028FFC8(p, x * dbgCellWidth, y * dbgCellHeight, dbgCellWidth, dbgCellHeight, *s++);
        x++;
    }
}
