#include "common.h"

extern s32 FieldScratchAlloc(s32);
extern void *occsTable[];

void OccsAlloc(s32 arg0) {
    s32 temp_v0;
    *((s32 *) (((u8 *) occsTable[0]) + 0)) = arg0;
    if (arg0 != 0) {
        temp_v0 = FieldScratchAlloc(arg0 * 0x98);
        if (temp_v0 != 0) {
            *((s32 *) (((u8 *) occsTable[0]) + 4)) = temp_v0;
            return;
        }
        *((s32 *) (((u8 *) occsTable[0]) + 0)) = 0;
        *((s32 *) (((u8 *) occsTable[0]) + 4)) = 0;
    }
}
