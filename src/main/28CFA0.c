/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern s32 temporal_reference;
extern s32 picture_coding_type;
extern s32 vbv_delay;
extern s32 full_pel_forward_vector;
extern s32 forward_f_code;
extern s32 full_pel_backward_vector;
extern s32 backward_f_code;

void _extensionAndUserData(void);
void _extraBitInformation(void);
u32 _getBits(s32);
void _pictureHeader(void);
void _updateTemporalReferenceTackingData(void);
void _pictureHeader(void) {
    s32 *p;

    p = &temporal_reference;
    *p = _getBits(0xA);
    p = &picture_coding_type;
    *p = _getBits(3);
    p = &vbv_delay;
    *p = _getBits(0x10);
    if (picture_coding_type == 2 || picture_coding_type == 3) {
        p = &full_pel_forward_vector;
        *p = _getBits(1);
        p = &forward_f_code;
        *p = _getBits(3);
    }
    if (picture_coding_type == 3) {
        p = &full_pel_backward_vector;
        *p = _getBits(1);
        p = &backward_f_code;
        *p = _getBits(3);
    }
    _extraBitInformation();
    _extensionAndUserData();
    _updateTemporalReferenceTackingData();
}
