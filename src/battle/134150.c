#include "common.h"

void IpPanelStatusIconSetActive(void *arg0, s32 arg1) {
    s32 temp_v0;
    temp_v0 = *((s32 *) (((u8 *) arg0) + 0));
    if (arg1 != 0) {
        if (temp_v0 <= 0) {
            *((s32 *) (((u8 *) arg0) + 0)) = 1;
            *((f32 *) (((u8 *) arg0) + 8)) = 160.0f;
            *((s32 *) (((u8 *) arg0) + 4)) = 0;
            *((f32 *) (((u8 *) arg0) + 0xC)) = 1.0f;
        }
    } else
        if (temp_v0 > 0) {
        *((s32 *) (((u8 *) arg0) + 0)) = -1;
    }
}
