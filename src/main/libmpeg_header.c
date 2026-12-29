/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libmpeg: picture, group and extension headers. */
/* volatile in delay slots */
#include "common.h"
#include "sce_mpeg.h"

typedef struct {
    s32 mode;
    u8 unk4[0x4];
    s64 a;
    s64 b;
} __attribute__((aligned(8))) Req;

u32 _getBits(s32 n);
extern s64 _sceMpegPicPts;
extern s64 _sceMpegPicDts;
extern s32 picture_coding_type;
void _nextStartCode(void);
void _sequenceHeader(void);
s32 _sceMpegDoCallback(sceMpeg *, Req *);
extern s32 temporal_reference;
extern s32 vbv_delay;
extern s32 full_pel_forward_vector;
extern s32 forward_f_code;
extern s32 full_pel_backward_vector;
extern s32 backward_f_code;
extern void (*_sceMpegExtensionTable[11])(void);
/* from here to the next function: the fields of the decoder state used */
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
extern s32 True_Framenum;
extern s32 Temporal_Reference_Base;
extern s32 True_Framenum_max;
extern s32 Temporal_Reference_GOP_Reset;
extern s32 temporal_reference_wrap;
extern s32 temporal_reference_old;
extern s32 _sceMpegGopSec;
extern s32 _sceMpegGopFrame;
extern s32 drop_flag;
extern s32 hour;
extern s32 minute;
extern s32 closed_gop;
extern s32 broken_link;
extern s32 load_intra_quantizer_matrix;
extern s32 load_non_intra_quantizer_matrix;
void _sceMpegIpuCmd(u32);
void _sceMpegIpuWait(void);
extern s32 progressive_sequence;
extern s32 frame_center_horizontal_offset;
extern s32 frame_center_vertical_offset;
extern s32 copyright_flag;
extern s32 copyright_identifier;
extern s32 original_or_copy;
extern s32 copyright_number_1;
extern s32 copyright_number_2;
extern s32 copyright_number_3;

void _groupOfPicturesHeader(void);
void _pictureHeader(void);
void _extensionAndUserData(void);
void _extraBitInformation(void);
void _updateTemporalReferenceTackingData(void);

s32 _getHeader(void) {
    Req r;

    for (;;) {
        _nextStartCode();
        switch (_getBits(32)) {
        case 0x1B3:
            _sequenceHeader();
            break;
        case 0x1B8:
            _groupOfPicturesHeader();
            break;
        case 0x100:
            _pictureHeader();
            r.mode = 5;
            r.a = -1;
            r.b = -1;
            _sceMpegDoCallback(_sceMpegCurMp, &r);
            _sceMpegPicPts = r.a;
            _sceMpegPicDts = r.b;
            return picture_coding_type;
        case 0x1B7:
            return 0;
        }
    }
}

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

void _extraBitInformation(void) {
    while (_getBits(1) != 0) {
        _flushBuffer(8);
    }
}

void _updateTemporalReferenceTackingData(void) {
    if ((picture_coding_type != 3) && (temporal_reference != temporal_reference_old)) {
        if (temporal_reference_wrap != 0) {
            temporal_reference_wrap = 0;
            Temporal_Reference_Base += 0x400;
        }
        if (temporal_reference < temporal_reference_old) {
            if (Temporal_Reference_GOP_Reset == 0) {
                temporal_reference_wrap = 1;
            }
        }
        Temporal_Reference_GOP_Reset = 0;
        temporal_reference_old = temporal_reference;
    }
    True_Framenum = Temporal_Reference_Base + temporal_reference;
    if ((temporal_reference_wrap != 0) && (temporal_reference_old >= temporal_reference)) {
        True_Framenum = (Temporal_Reference_Base + temporal_reference) + 0x400;
    }
    True_Framenum_max = (True_Framenum_max < True_Framenum) ? (True_Framenum) : (True_Framenum_max);
}

void _groupOfPicturesHeader(void) {
    s32 *p0 = &drop_flag;
    s32 *p1 = &hour;
    s32 *p2 = &minute;
    s32 *p3 = &_sceMpegGopSec;
    s32 *p4 = &_sceMpegGopFrame;
    s32 *p5 = &closed_gop;
    s32 *p6 = &broken_link;

    _sceMpegCurMp->sys->unkE8 = 0;
    Temporal_Reference_Base = True_Framenum_max + 1;
    Temporal_Reference_GOP_Reset = 1;
    *p0 = _getBits(1);
    *p1 = _getBits(5);
    *p2 = _getBits(6);
    _getBits(1);
    *p3 = _getBits(6);
    *p4 = _getBits(6);
    *p5 = _getBits(1);
    *p6 = _getBits(1);
    _extensionAndUserData();
}

void _quantMatrixExtension(void) {
    s32 *p;

    p = &load_intra_quantizer_matrix;
    if ((*p = _getBits(1)) != 0) {
        _sceMpegIpuWait();
        _sceMpegIpuCmd(0x50000000);
        _sceMpegIpuWait();
    }
    p = &load_non_intra_quantizer_matrix;
    if ((*p = _getBits(1)) != 0) {
        _sceMpegIpuWait();
        _sceMpegIpuCmd(0x58000000);
        _sceMpegIpuWait();
    }
    if (_getBits(1) != 0) {
        _sceMpegError(STR_00400130);
    }
    if (_getBits(1) != 0) {
        _sceMpegError(STR_00400158);
    }
}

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

void _copyrightExtension(void) {
    s32 *p;

    p = &copyright_flag;
    *p = _getBits(1);
    p = &copyright_identifier;
    *p = _getBits(8);
    p = &original_or_copy;
    *p = _getBits(1);
    _getBits(7);
    _getBits(1);
    p = &copyright_number_1;
    *p = _getBits(0x14);
    _getBits(1);
    p = &copyright_number_2;
    *p = _getBits(0x16);
    _getBits(1);
    p = &copyright_number_3;
    *p = _getBits(0x16);
}
