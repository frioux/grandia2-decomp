/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern void _writeFrame();
extern void _writeFieldPair(s32, s32, s32);
extern void *_sceMpegCurMp;
extern s32 _sceMpegFwdRefFrame;
extern s32 _sceMpegAuxFrame;
extern s32 _sceMpegFwdRefTop;
extern s32 _sceMpegAuxTop;
extern s32 _sceMpegFwdRefBottom;
extern s32 _sceMpegAuxBottom;
extern s32 picture_coding_type;
extern s32 picture_structure;

void _frameReorder(s32 arg0, s32 arg1) {
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    void *temp_s0;
    temp_s0 = *((void **) (((u8 *) _sceMpegCurMp) + 0x40));
    if (arg1 != 0) {
        if (picture_structure == 3) {
            if (picture_coding_type == 3) {
                var_a0 = _sceMpegAuxFrame;
            } else {
                var_a0 = _sceMpegFwdRefFrame;
            }
            _writeFrame(var_a0, arg0 - 1);
        } else {
            if (picture_coding_type == 3) {
                var_a0_2 = _sceMpegAuxTop;
                var_a1 = _sceMpegAuxBottom;
            } else {
                var_a0_2 = _sceMpegFwdRefTop;
                var_a1 = _sceMpegFwdRefBottom;
            }
            _writeFieldPair(var_a0_2, var_a1, arg0 - 1);
        }
    }
    if ((*((s32 *) (((u8 *) temp_s0) + 0xF8))) == 1) {
        *((s32 *) (((u8 *) temp_s0) + 0xF8)) = 2;
    }
}
