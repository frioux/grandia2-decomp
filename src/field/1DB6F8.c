#include "common.h"

extern void *D_00238DE8;

s32 ChrTenantAreaGet(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(D_00238DE8) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(D_00238DE8) + 4) + (arg0 * 0x68);
}
