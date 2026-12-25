#include "common.h"

extern s32 *func_00272918(s32);
extern void func_002A6A80(char *, s32);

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
