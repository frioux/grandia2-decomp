/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern void _sceMpegIpuVdec(s32);

void _getDmvector(void) {
    _sceMpegIpuVdec(3);
    NO_TAIL_CALL();
}
