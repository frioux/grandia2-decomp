/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern s32 picture_structure;

s32 _decodeFramePicture(void);
s32 _decodeFieldPictures(s32, s32, s32);
s32 _decodePicture(s32 arg0, s32 arg1, s32 arg2) {
    if (picture_structure != 3) {
        return _decodeFieldPictures(arg0, arg1, arg2);
    }
    return _decodeFramePicture();
}
