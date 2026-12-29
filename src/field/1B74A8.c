#include "common.h"

extern void *gSaveData;

void FieldCompassSetPlace(s32 arg0) {
    *(s8 *)((u8 *)(gSaveData) + 0x669) = (s8) (arg0 - 1);
}
