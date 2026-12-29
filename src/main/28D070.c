/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
/* volatile in delay slots */
#include "common.h"

extern void (*_sceMpegExtensionTable[11])(void);

void _extensionAndUserData(void);
void _flushBuffer(u32);
u32 _getBits(s32);
void _nextStartCode(void);
u32 _showBits(s32);
void _extensionAndUserData(void) {
    u32 code, id;

    _nextStartCode();
    while ((code = _showBits(32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            _flushBuffer(32);
            id = _getBits(4);
            id = id > 10 ? 0 : id;
            _sceMpegExtensionTable[id]();
            _nextStartCode();
        } else {
            _flushBuffer(32);
            _nextStartCode();
        }
    }
}

/* from here to the next function: the fields of the decoder state used */
typedef struct {
    u8 pad0[0xD4];
    s32 firstFieldStructure;
} SceMpegSys;

typedef struct {
    u8 pad0[0x40];
    SceMpegSys *sys;
} sceMpeg;

extern sceMpeg *_sceMpegCurMp;
extern s32 f_code[2][2];
extern s32 intra_dc_precision;
extern s32 picture_structure;
extern s32 top_field_first;
extern s32 frame_pred_frame_dct;
extern s32 concealment_motion_vectors;
extern s32 intra_vlc_format;
extern s32 repeat_first_field;
extern s32 chroma_420_type;
extern s32 progressive_frame;
extern s32 composite_display_flag;
extern s32 v_axis;
extern s32 field_sequence;
extern s32 sub_carrier;
extern s32 burst_amplitude;
extern s32 sub_carrier_phase;
extern s32 q_scale_type;
extern s32 alternate_scan;

void _pictureCodingExtension(void) {
    SceMpegSys *p;

    p = _sceMpegCurMp->sys;
    f_code[0][0] = _getBits(4);
    f_code[0][1] = _getBits(4);
    f_code[1][0] = _getBits(4);
    f_code[1][1] = _getBits(4);
    intra_dc_precision = _getBits(2);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFFCFFFF) | (intra_dc_precision << 16);
    picture_structure = _getBits(2);
    if (p->firstFieldStructure == 0) {
        p->firstFieldStructure = picture_structure;
    }
    top_field_first = _getBits(1);
    frame_pred_frame_dct = _getBits(1);
    concealment_motion_vectors = _getBits(1);
    q_scale_type = _getBits(1);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFBFFFFF) | (q_scale_type << 22);
    intra_vlc_format = _getBits(1);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFDFFFFF) | (intra_vlc_format << 21);
    alternate_scan = _getBits(1);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFEFFFFF) | (alternate_scan << 20);
    repeat_first_field = _getBits(1);
    chroma_420_type = _getBits(1);
    progressive_frame = _getBits(1);
    composite_display_flag = _getBits(1);
    if (composite_display_flag != 0) {
        v_axis = _getBits(1);
        field_sequence = _getBits(3);
        sub_carrier = _getBits(1);
        burst_amplitude = _getBits(7);
        sub_carrier_phase = _getBits(8);
    }
}
