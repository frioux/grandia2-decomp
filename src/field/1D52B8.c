#include "common.h"

extern s32 *gChrTenantModelSets[];

void *ChrTenantModelSetAlloc(void) {
    s32 *temp_a0;
    s32 temp_v1;
    temp_a0 = gChrTenantModelSets[0];
    temp_v1 = *temp_a0;
    *temp_a0 = temp_v1 + 1;
    return (s32 *) (((u8 *) temp_a0) + ((temp_v1 * 0x58) + 4));
}
