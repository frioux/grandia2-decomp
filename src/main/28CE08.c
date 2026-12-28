/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern void _flushBuffer(s32);
extern s32 _getBits(s32);
extern void _extraBitInformation();
extern u32 quantizer_scale_code;
extern u32 intra_slice;

s32 _sliceHeader(void) {
    quantizer_scale_code = _getBits(5);
    if (_getBits(1) != 0) {
        intra_slice = _getBits(1);
        _flushBuffer(7);
        _extraBitInformation();
    } else {
        intra_slice = 0;
    }
    return 0;
}
