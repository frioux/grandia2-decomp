/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceMpegBitsStale;
extern s32 _sceMpegIpuCmdInvalidatesBfr[16];

void _sceMpegIpuCmd(u32 arg0) {
    *(volatile u32 *)0x10002000 = arg0;
    _sceMpegBitsStale = _sceMpegIpuCmdInvalidatesBfr[arg0 >> 28];
}
