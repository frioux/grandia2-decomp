#include "common.h"

extern s32 *thTexMemListGet(s32);
extern void scePrintf(char *, s32);
extern s32 njPaletteMode;
extern void thSetPaletteData(s32, s32, s32, s32);

void njSetPaletteBankNumG(s32 number, s32 bank) {
    s32 *entry = thTexMemListGet(number);

    if (entry != 0) {
        entry[1] = bank;
    } else {
        scePrintf(STR_003FD010, number);
        while (1) {
        }
    }
}

void njSetPaletteData(s32 a, s32 b, s32 c) {
    thSetPaletteData(njPaletteMode, a, b, c);
}
