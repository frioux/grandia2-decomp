/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

u32 _sceMpegBsGetBits(s32, s32);
s32 _sceMpegBsShowBits(u64 *, s32);
s32 _sceMpegSystemHeader(s32, void *);
s32 _sceMpegSystemHeader(s32 arg0, void *arg1) {
    _sceMpegBsGetBits(arg0, 0x38);
    _sceMpegBsGetBits(arg0, 0x28);
    while (_sceMpegBsShowBits(arg0, 1) == 1) {
        _sceMpegBsGetBits(arg0, 0x18);
    }
    return 1;
}
