#include "common.h"

extern s32 FieldStaticAlloc32(s32);
extern s32 gFldTreasureBuffer;
extern s32 gFldTreasureBufferEnd;

void FldTreasureBufferAlloc(void) {
    s32 temp_v0;
    temp_v0 = FieldStaticAlloc32(0x60000);
    gFldTreasureBuffer = temp_v0;
    gFldTreasureBufferEnd = temp_v0 + 0x60000;
}
