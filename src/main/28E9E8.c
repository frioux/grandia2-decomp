/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceMpegBsShowBits();
extern void _sceMpegBsFlushBits(s32, s32);

s32 _sceMpegBsGetBits(s32 arg0, s32 arg1) {
    s32 temp_s2;

    temp_s2 = _sceMpegBsShowBits();
    _sceMpegBsFlushBits(arg0, arg1);
    return temp_s2;
}
