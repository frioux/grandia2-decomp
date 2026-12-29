/* Textures: setting a palette's data. */
#include "common.h"
/* G: 8 */

extern s32 njPaletteMode[];
extern s8 thPaletteBankMode[];
extern s32 thPaletteBankLoaded[];
extern u32 thPaletteData[];
extern char D_003FE718[];
extern void scePrintf(char *, ...);
extern void njMemCopy2(void *, void *, s32);
extern void njMemCopy4(void *, void *, s32);

void thSetPaletteData(s32 mode, s32 offset, s32 count, void *data) {
    s32 i;
    u32 *entries;
    switch (mode & 0xFF) {
    case 0:
    case 1:
        i = 1;
        break;
    case 2:
        i = 2;
        break;
    case 6:
        break;
    default:
        scePrintf(D_003FE718, njPaletteMode[0]);
        for (;;) {
        }
    }
    for (i = offset / 16; i < (((offset + count) + 15) / 16); i++) {
        thPaletteBankMode[i] = njPaletteMode[0];
        thPaletteBankLoaded[i] = 0;
    }
    entries = thPaletteData + offset;
    if (mode != 6) {
        njMemCopy2(entries, data, count);
    } else {
        njMemCopy4(entries, data, count);
    }
}
