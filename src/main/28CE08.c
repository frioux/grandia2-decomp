/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern void _flushBuffer(s32);
extern s32 _getBits(s32);
extern void _extraBitInformation();
extern u32 D_003F8E00;
extern u32 D_003F9480;

s32 func_0028CE08(void) {
    D_003F8E00 = _getBits(5);
    if (_getBits(1) != 0) {
        D_003F9480 = _getBits(1);
        _flushBuffer(7);
        _extraBitInformation();
    } else {
        D_003F9480 = 0;
    }
    return 0;
}
