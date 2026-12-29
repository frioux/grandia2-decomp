/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern void printf(s32 *, s32);
extern s32 _sceMpegErrorFmt;
extern void _sceMpegError(void *);
extern void sprintf(void *, s32, s32);

void _sceMpegPrintError(s32 arg0) {
    printf(&_sceMpegErrorFmt, arg0);
}

void _sceMpegErrorf(s32 arg0, s32 arg1) {
    u8 sp[256];
    sprintf(sp, arg0, arg1);
    _sceMpegError(sp);
}
