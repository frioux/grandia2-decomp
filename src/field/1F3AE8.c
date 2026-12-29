#include "common.h"

extern s32 *FieldStaticAlloc32(s32);
extern u32 *gFldTreasureList;

void FldTreasureAlloc(void) {
    gFldTreasureList = FieldStaticAlloc32(0x1000);
    *gFldTreasureList = 0;
}
