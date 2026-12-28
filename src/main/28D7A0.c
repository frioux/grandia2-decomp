/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern void _sceMpegError(s32 *);
extern s32 _pictureData(s32);
extern s32 Second_Field;
extern s32 picture_structure;
typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Stream;
extern Stream *_sceMpegCurFrame;
extern Stream *_sceMpegCurTop;
extern Stream *_sceMpegCurBottom;
extern s32 _sceMpegOddFieldPicturesStr;
extern s32 _sceMpegPicStructureStr;

s32 _decodePictureData(s32 arg0) {
    s32 result;
    Stream *stream;

    if (picture_structure == 3) {
        if (Second_Field != 0) {
            _sceMpegError(&_sceMpegOddFieldPicturesStr);
            Second_Field = 0;
        }
    }
    switch (picture_structure) {
    case 3:
        stream = _sceMpegCurFrame;
        break;
    case 1:
        stream = _sceMpegCurTop;
        break;
    case 2:
        stream = _sceMpegCurBottom;
        break;
    default:
        stream = _sceMpegCurFrame;
        _sceMpegError(&_sceMpegPicStructureStr);
        break;
    }
    result = _pictureData(arg0);
    if (result != 0) {
        stream->unk28 = 1;
    }
    return result;
}
