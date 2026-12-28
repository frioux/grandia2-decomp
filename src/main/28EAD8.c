/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

u32 _sceMpegBsGetPtr(void *arg0, s32 arg1) {
    u32 var_v1;

    var_v1 = *(s32 *)((u8 *)(arg0) + 8) + (arg1 >> 3);
    if (var_v1 >= (u32) *(u32 *)((u8 *)(arg0) + 0x24)) {
        var_v1 -= *(s32 *)((u8 *)(arg0) + 0x28);
    }
    return var_v1;
}
