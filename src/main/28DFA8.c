/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern void *_sceMpegCurMp;
extern s32 _sceMpegBitstreamFramenum;
extern s32 _sceMpegPictureDone;

void _sceMpegSetPictureReady(void) {
    void *temp_a0;
    temp_a0 = *((void **) (((u8 *) _sceMpegCurMp) + 0x40));
    if ((*((s32 *) (((u8 *) temp_a0) + 8))) != 2) {
        *((s32 *) (((u8 *) temp_a0) + 0xAC)) = (s32) _sceMpegBitstreamFramenum;
        *((s32 *) (((u8 *) temp_a0) + 8)) = 2;
    }
    _sceMpegPictureDone = 1;
}
