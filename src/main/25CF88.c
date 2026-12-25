#include "common.h"

extern s32 *func_00272918(s32);
extern void func_002A6A80(char *, s32);
extern s32 D_002E7198;
extern void njSetPaletteData(s32, s32, s32, s32);

void njSetPaletteBankNumG(s32 number, s32 bank) {
    s32 *entry = func_00272918(number);

    if (entry != 0) {
        entry[1] = bank;
    } else {
        func_002A6A80(STR_003FD010, number);
        while (1) {
        }
    }
}

void func_0025CFF0(s32 a, s32 b, s32 c) {
    njSetPaletteData(D_002E7198, a, b, c);
}
