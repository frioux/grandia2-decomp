/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void func_00288AE0(s32);
extern s32 _sceMpegBitstreamFramenum;

s32 _sceMpegOutputLastFrame(void *arg0) {
    s32 var_a0;
    void *temp_s1;

    temp_s1 = *(void **)((u8 *)(arg0) + 0x40);
    var_a0 = 0;
    if ((*(s32 *)((u8 *)(temp_s1) + 4) != 0) && (*(s32 *)((u8 *)(temp_s1) + 8) != 0)) {
        func_00288AE0(_sceMpegBitstreamFramenum);
        var_a0 = 1;
        *(s32 *)((u8 *)(arg0) + 8) = (s32) (_sceMpegBitstreamFramenum - *(s32 *)((u8 *)(temp_s1) + 0xAC));
        *(s32 *)((u8 *)(temp_s1) + 4) = 0;
    }
    return var_a0;
}
