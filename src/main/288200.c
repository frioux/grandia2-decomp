/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern u32 _sceMpegInputBuf;
extern u32 _sceMpegInputSize;

void _sceMpegSendBsChain(u32, s32);
void sceMpegAddBs(s32, s32, s32);
void sceMpegAddBs(s32 arg0, s32 arg1, s32 arg2) {
    s32 size = (arg2 + 0x13) / 16 * 16;
    _sceMpegInputBuf = arg1;
    _sceMpegInputSize = size;
    _sceMpegSendBsChain(arg1, size);
}
