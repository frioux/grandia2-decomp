/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern s32 _getBits(s32);
extern s32 progressive_sequence;
extern s32 picture_structure;
extern s32 top_field_first;
extern s32 repeat_first_field;
extern s32 frame_center_horizontal_offset;
extern s32 frame_center_vertical_offset;

void _pictureDisplayExtension(void) {
    s32 temp_s0;
    s32 var_s1;
    s32 var_s2;
    if (progressive_sequence != 0) {
        if (repeat_first_field != 0) {
            var_s2 = (top_field_first != 0) ? (3) : (2);
        } else {
            goto block_4;
        }
    } else
        if (picture_structure != 3) {
        block_4:
        var_s2 = 1;
    } else {
        var_s2 = (repeat_first_field != 0) ? (picture_structure) : (2);
    }
    var_s1 = 0;
    if (var_s2 > 0) {
        do {
            temp_s0 = var_s1 * 4;
            var_s1 += 1;
            *((s32 *) (temp_s0 + ((u8 *) (&frame_center_horizontal_offset)))) = _getBits(0x10);
            _getBits(1);
            *((s32 *) (temp_s0 + ((u8 *) (&frame_center_vertical_offset)))) = _getBits(0x10);
            _getBits(1);
        }
        while (var_s1 < var_s2);
    }
}
