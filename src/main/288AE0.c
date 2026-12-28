/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern void _sceMpegError(s32 *, s32);
extern void _writeFrame(s32, s32);
extern void _writeFieldPair(s32, s32, s32);
extern s32 _sceMpegBwdRefFrame;
extern s32 _sceMpegBwdRefTop;
extern s32 _sceMpegBwdRefBottom;
extern s32 Second_Field;
extern s32 picture_structure;
extern s32 _sceMpegSecondFieldMissingStr;

void _outputLastFrameOfSequence(s32 arg0) {
    if (Second_Field != 0) {
        _sceMpegError(&_sceMpegSecondFieldMissingStr, arg0);
    } else if (picture_structure == 3) {
        _writeFrame(_sceMpegBwdRefFrame, arg0 - 1);
    } else {
        _writeFieldPair(_sceMpegBwdRefTop, _sceMpegBwdRefBottom, arg0 - 1);
    }
    Second_Field = 0;
}
