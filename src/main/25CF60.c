#include "common.h"

extern u8 *thTexListGetNum(s32);

void njSetPaletteBankNum(s32 a, s32 value) {
    *(s32 *)(thTexListGetNum(a) + 4) = value;
}
