/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

void _flushBuffer(u32);
void _nextStartCode(void);
void _sceMpegIpuWait(void);
u32 _showBits(s32);
void _nextStartCode(void) {
    s32 n;

    _sceMpegIpuWait();
    n = -(*(volatile s32 *)0x10002020 & 7) & 7;
    if (n != 0) {
        _flushBuffer(n);
    }
    while (_showBits(0x18) != 1) {
        _flushBuffer(8);
    }
}
