/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern s32 MPEG2_Flag;

void _sceMpegResetMpeg2Flag(void);
void _sceMpegSetIpuMp1(s32);
void _sceMpegResetMpeg2Flag(void) {
    MPEG2_Flag = 0;
    _sceMpegSetIpuMp1(1);
}
