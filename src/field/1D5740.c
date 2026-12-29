#include "common.h"

extern s32 FieldScratchAlloc(s32);
extern void *chrTenantTracks[];

void ChrTenantTrackAlloc(s32 arg0) {
    s32 temp_v0;
    *((s32 *) (((u8 *) chrTenantTracks[0]) + 0)) = arg0;
    if (arg0 != 0) {
        temp_v0 = FieldScratchAlloc(arg0 * 0xC6);
        if (temp_v0 != 0) {
            *((s32 *) (((u8 *) chrTenantTracks[0]) + 4)) = temp_v0;
            return;
        }
        *((s32 *) (((u8 *) chrTenantTracks[0]) + 0)) = 0;
        *((s32 *) (((u8 *) chrTenantTracks[0]) + 4)) = 0;
    }
}
