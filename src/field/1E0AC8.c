#include "common.h"

extern s32 FieldScratchAlloc(s32);
extern void *evtAreas[];

void func_001E0AC8(s32 arg0) {
    s32 temp_v0;
    *((s32 *) (((u8 *) evtAreas[0]) + 0)) = arg0;
    if (arg0 != 0) {
        temp_v0 = FieldScratchAlloc(arg0 * 0x70);
        if (temp_v0 != 0) {
            *((s32 *) (((u8 *) evtAreas[0]) + 4)) = temp_v0;
            return;
        }
        *((s32 *) (((u8 *) evtAreas[0]) + 0)) = 0;
        *((s32 *) (((u8 *) evtAreas[0]) + 4)) = 0;
    }
}
