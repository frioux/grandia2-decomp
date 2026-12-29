/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"
#include "sce_mpeg.h"

extern SceMpegMbSlots _sceMpegMbSlots;
extern s32 mb_width;
extern s32 mb_height;
extern s32 picture_structure;
s32 _pictureData(s32);
s32 _sceMpegCheckBdec(void);
void _sceMpegError(s32);
void _sceMpegFinishMacroblock(s32);
void _sceMpegIpuWait(void);
s32 _slice(s32, s32);
extern u8 _sceMpegSkipPictureStr[];
s32 _pictureData(s32 arg0) {
    s32 n;
    s32 r;

    n = mb_width * mb_height;
    _sceMpegMbSlots.cur = 0;
    _sceMpegMbSlots.unk284 = 0;
    if (picture_structure != 3) {
        n >>= 1;
    }
    do {
        r = _slice(arg0, n);
    } while (r == 1 || r == 3);
    _sceMpegIpuWait();
    if (_sceMpegCheckBdec() == 0) {
        r = 2;
    }
    while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
    }
    if (r == 0) {
        _sceMpegFinishMacroblock(_sceMpegMbSlots.cur == 0);
    }
    if ((u32)(r - 1) < 2) {
        _sceMpegError(_sceMpegSkipPictureStr);
    }
    return r == 0;
}
