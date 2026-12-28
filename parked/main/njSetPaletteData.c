/* score 355: the delay slot of the last case test, and the padding of the hang loop that follows from it. */
#include "common.h"
/* G: 8 */

extern s32 D_002E7198[];
extern s8 D_003E98B0[];
extern s32 D_003E98F0[];
extern u32 D_003E84A0[];
extern char D_003FE718[];
extern void scePrintf(char *, ...);
extern void func_0025A328(void *, void *, s32);
extern void func_0025A338(void *, void *, s32);

void njSetPaletteData(s32 mode, s32 offset, s32 count, void *data) {
    s32 i;
    u32 *entries;
    if ((mode & 0xFF) != 2 && (mode & 0xFF) != 0 && (mode & 0xFF) != 1 && (mode & 0xFF) != 6) {
        scePrintf(D_003FE718, D_002E7198[0]);
        for (;;) {
        }
    }
    for (i = offset / 16; i < (((offset + count) + 15) / 16); i++) {
        D_003E98B0[i] = D_002E7198[0];
        D_003E98F0[i] = 0;
    }
    entries = D_003E84A0 + offset;
    if (mode != 6) {
        func_0025A328(entries, data, count);
    } else {
        func_0025A338(entries, data, count);
    }
}
