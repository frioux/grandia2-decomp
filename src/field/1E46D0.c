#include "common.h"

extern s32 EvtAreaGet(s16);
extern void EvtAreaStopOcc(s32);

void OccPathEnd(s32 arg0) {
    s32 temp_v0;
    void *temp_a0;

    temp_a0 = arg0 + 0x20;
    if (*(s16 *)((u8 *)(temp_a0) + 2) == 1) {
        temp_v0 = EvtAreaGet(*(s16 *)((u8 *)(temp_a0) + 4));
        if (temp_v0 != 0) {
            EvtAreaStopOcc(temp_v0);
        }
    }
}
