/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

s32 _sceMpegBsMarkerBit(s32);
s32 _sceMpegBsShowBits(u64 *, s32);
void _sceMpegBsFlushBits(s32, s32);
s32 _sceMpegBsMarkerBit(s32 arg0) {
    s32 r;

    r = _sceMpegBsShowBits(arg0, 1);
    _sceMpegBsFlushBits(arg0, 1);
    return r;
}
