#include "common.h"

extern s32 FieldScratchAlloc(s32);
extern void *chrTenantAreas[];

void ChrTenantAreaSetCount(s32 arg0) {
    s32 temp_v0;
    *((s32 *) (((u8 *) chrTenantAreas[0]) + 0)) = arg0;
    if (arg0 != 0) {
        temp_v0 = FieldScratchAlloc(arg0 * 0x68);
        if (temp_v0 != 0) {
            *((s32 *) (((u8 *) chrTenantAreas[0]) + 4)) = temp_v0;
            return;
        }
        *((s32 *) (((u8 *) chrTenantAreas[0]) + 0)) = 0;
        *((s32 *) (((u8 *) chrTenantAreas[0]) + 4)) = 0;
    }
}
