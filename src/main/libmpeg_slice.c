/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libmpeg: slices, macroblocks and motion vectors. */
/* volatile in delay slots */
#include "common.h"
#include "sce_mpeg.h"

#define REG(a) (*(volatile u32 *)(a))

typedef struct {
    s32 type;
    u8 unk4[0x1C];
} SceMpegCbData;

typedef struct {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} Rect;

typedef struct {
    s32 x;
    s32 y;
} Pt;

typedef struct {
    s32 unk0[8];
} Info;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 pad8[2];
    s32 unk10;
    s32 unk14;
} A;

extern u32 _sceMpegBfr;
extern s32 _sceMpegIncnt;
void _sceMpegDoCallback(s32 *, SceMpegCbData *);
void _sceMpegIpuWait(void);
extern s32 picture_structure;
extern s32 top_field_first;
extern s32 Fault_Flag;
extern s32 MPEG2_Flag;
extern SceMpegMbSlots _sceMpegMbSlots;
extern s32 mb_width;
extern s32 mb_height;
void _sceMpegFinishMacroblock(s32);
extern void _nextStartCode();
extern s32 _sliceHeader();
extern s32 _sceMpegDcReset;
s32 _motionCompensation(s32, s32, s32, s32, s32 *, s32 *, s32 *);
u32 _getBits(s32 n);
extern s32 picture_coding_type;
void _sceMpegIpuCmd(u32);
extern s32 full_pel_forward_vector;
extern s32 forward_f_code;
extern s32 full_pel_backward_vector;
extern s32 backward_f_code;
extern s32 f_code[2][2];
extern s32 frame_pred_frame_dct;
extern s32 concealment_motion_vectors;
extern s32 quantizer_scale_code;

s32 _slice(s32 unused, s32 n);
s32 _skippedMacroblock(A *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
s32 _decodeMacroblock(s32 *macroblock_type, s32 *motion_type, s32 *dct_type, s32 PMV[2][2][2], s32 mvfs[2][2], s32 *dmvector);
s32 _getDmvector(void);
void _motionVector(s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale, s32 full_pel_vector);
void _motionVectors(s32 PMV[2][2][2], s32 *dmvector, s32 motion_vertical_field_select[2][2], s32 s, s32 motion_vector_count, s32 mv_format, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale);

void _sceMpegSetIpuMp1(s32 arg0) {
    *(s32 *)0x10002010 = (*(s32 *)0x10002010 & 0xFF7FFFFF) | (arg0 << 0x17);
}

static inline void DIntr(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

static inline void EIntr(void) {
    __asm__ volatile("ei");
}

/* Waits for a block decode to end; recovers when the IPU reports an error. */
s32 _sceMpegCheckBdec(void) {
    SceMpegCbData data;
    SceMpegCbData reset;
    s32 ret;
    s64 top;
    s32 bp;
    s32 raw;

    ret = 1;
    _sceMpegIpuWait();
    while (REG(0x1000B020) != 0 && !(REG(0x10002010) & 0x4000)) {
        if (REG(0x1000B420) == 0 && !(REG(0x1000B400) & 0x100)) {
            data.type = 1;
            _sceMpegDoCallback(_sceMpegCurMp, &data);
        }
    }
    raw = REG(0x10002020);
    top = *(s64 *)0x10002030;
    _sceMpegBfr = top;
    if (top < 0) {
        bp = raw & 0x1F;
        _sceMpegIncnt = bp != 0 ? 32 - bp : 0;
    } else {
        _sceMpegIncnt = 32;
    }
    if (REG(0x10002010) & 0x4000) {
        _sceMpegError(STR_00400000);
        reset.type = 2;
        _sceMpegDoCallback(_sceMpegCurMp, &reset);
        *(volatile u32 *)0x10002010 = 0x40000000;
        reset.type = 3;
        _sceMpegDoCallback(_sceMpegCurMp, &reset);
        DIntr();
        REG(0x1000F590) = REG(0x1000F520) | 0x10000;
        REG(0x1000B000) = 0;
        REG(0x1000F590) = REG(0x1000F520) & ~0x10000;
        EIntr();
        ret = 0;
        REG(0x1000B020) = 0;
    }
    return ret;
}

s32 _getDmvector(void) {
    return _sceMpegIpuVdec(3);
}

void _calcDMV(Rect *r, Pt *p, s32 w, s32 h) {
    if (picture_structure == 3) {
        if (top_field_first != 0) {
            r->x0 = ((w) > 0 ? ((w) + 1) >> 1 : (w) >> 1) + p->x;
            r->y0 = ((h) > 0 ? ((h) + 1) >> 1 : (h) >> 1) + p->y - 1;
            r->x1 = (((w) * 3 + ((w) > 0 ? 1 : 0)) >> 1) + p->x;
            r->y1 = (((h) * 3 + ((h) > 0 ? 1 : 0)) >> 1) + p->y + 1;
        } else {
            r->x0 = (((w) * 3 + ((w) > 0 ? 1 : 0)) >> 1) + p->x;
            r->y0 = (((h) * 3 + ((h) > 0 ? 1 : 0)) >> 1) + p->y - 1;
            r->x1 = ((w) > 0 ? ((w) + 1) >> 1 : (w) >> 1) + p->x;
            r->y1 = ((h) > 0 ? ((h) + 1) >> 1 : (h) >> 1) + p->y + 1;
        }
        return;
    }
    r->x0 = ((w) > 0 ? ((w) + 1) >> 1 : (w) >> 1) + p->x;
    r->y0 = ((h) > 0 ? ((h) + 1) >> 1 : (h) >> 1) + p->y;
    if (picture_structure == 1) {
        r->y0 = r->y0 - 1;
    } else {
        r->y0 = r->y0 + 1;
    }
}

s32 _getMacroblockAddressIncrement(void) {
    s32 val = 0;
    u32 code;
    s32 cont;

    do {
        code = _sceMpegIpuVdec(0);
        switch (code) {
        case 0x22:
            cont = 1;
            break;
        case 0x23:
            cont = 1;
            val += 33;
            break;
        case 0:
            {
                u32 v = _showBits(11);
                if (MPEG2_Flag != 0 && v == 15) {
                    _flushBuffer(11);
                    cont = 1;
                    break;
                }
            }
            _sceMpegErrorf(STR_00400020, code);
            Fault_Flag = 1;
            return 1;
        default:
            val += code;
            cont = 0;
            break;
        }
    } while (cont);
    return val;
}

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
        _sceMpegError(STR_00400058);
    }
    return r == 0;
}

s32 _sliceA0(s32 arg0, s32 *arg1, s32 *arg2, Info *info) {
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    Fault_Flag = 0;
    _nextStartCode();
    temp_v0 = _showBits(0x20);
    if (((u32) (temp_v0 - 0x101)) >= 0xAFU) {
        _sceMpegErrorf(STR_00400078, temp_v0);
        return 2;
    }
    _flushBuffer(0x20);
    temp_s2 = _sliceHeader();
    temp_v0_2 = _getMacroblockAddressIncrement();
    *arg2 = temp_v0_2;
    if (Fault_Flag != 0) {
        _sceMpegError(STR_004000A0);
        return 1;
    }
    *arg1 = (((((temp_s2 << 7) + (temp_v0 & 0xFF)) - 1) * mb_width) + temp_v0_2) - 1;
    *arg2 = 1;
    _sceMpegDcReset = 1;
    info->unk0[5] = 0;
    info->unk0[4] = 0;
    info->unk0[1] = 0;
    info->unk0[0] = 0;
    info->unk0[7] = 0;
    info->unk0[6] = 0;
    info->unk0[3] = 0;
    info->unk0[2] = 0;
    return 0;
}

s32 _slice(s32 unused, s32 n) {
    u8 buf[0x20];
    u8 b20[0x10];
    u8 b30[0x10];
    s32 i;
    s32 cnt;
    s32 a;
    s32 b;
    s32 c;
    s32 ret;

    i = 0;
    cnt = 0;
    ret = _sliceA0(n, &i, &cnt, buf);
    if (ret != 0) {
        return ret;
    }
    Fault_Flag = 0;
    for (;;) {
        if (i >= n) {
            return 0;
        }
        _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].skipped = 0;
        if (_sceMpegCheckBdec() == 0) {
            return 2;
        }
        if (cnt == 0) {
            if (_showBits(0x17) == 0 || Fault_Flag != 0) {
                Fault_Flag = 0;
                return 3;
            }
            cnt = _getMacroblockAddressIncrement();
            if (Fault_Flag != 0) {
                Fault_Flag = 0;
                return 1;
            }
        }
        if (i >= n) {
            _sceMpegError(STR_004000C0);
            return 2;
        }
        if (cnt == 1) {
            if (_decodeMacroblock(&a, &b, &c, buf, b20, b30) == 0) {
                Fault_Flag = 0;
                return 1;
            }
        } else {
            if (_skippedMacroblock(buf, &b, b20, &a) == 0) {
                goto fail;
            }
        }
        if (_motionCompensation(i, cnt, a, b, buf, b20, b30) == 0) {
        fail:
            Fault_Flag = 0;
            return 2;
        }
        if (i != 0) {
            _sceMpegFinishMacroblock(_sceMpegMbSlots.cur ^ 1);
        }
        i++;
        cnt--;
        _sceMpegMbSlots.cur ^= 1;
    }
}

s32 _skippedMacroblock(A *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    s32 ret;

    ret = 1;
    _sceMpegDcReset = 1;
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].skipped = 1;
    if (picture_coding_type == 2) {
        arg0->unk14 = 0;
        arg0->unk10 = 0;
        arg0->unk4 = 0;
        arg0->unk0 = 0;
    }
    if (picture_structure == 3) {
        *arg1 = 2;
    } else {
        *arg1 = 1;
        arg2[0] = arg2[1] = picture_structure == 2;
    }
    if (picture_coding_type == 1) {
        _sceMpegError(STR_004000E0);
        ret = 0;
    }
    *arg3 &= ~1;
    return ret;
}

s32 _decodeMacroblock(s32 *macroblock_type, s32 *motion_type, s32 *dct_type, s32 PMV[2][2][2], s32 mvfs[2][2], s32 *dmvector) {
    s32 motion_vector_count, mv_format, dmv, mvscale;
    SceMpegMbSlot *e;
    u32 dcr;
    u32 c;

    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xF8FFFFFF) | (picture_coding_type << 24);
    *macroblock_type = _sceMpegIpuVdec(1);
    if (*macroblock_type == 0) {
        _sceMpegError(STR_00400110);
        Fault_Flag = 1;
        return 0;
    }

    if (*macroblock_type & 0xC) {
        if (picture_structure == 3 && frame_pred_frame_dct) {
            *motion_type = 2;
        } else {
            *motion_type = _getBits(2);
        }
    } else if ((*macroblock_type & 1) && concealment_motion_vectors) {
        *motion_type = (picture_structure == 3) ? 2 : 1;
    }

    if (picture_structure == 3) {
        motion_vector_count = (*motion_type == 1) ? 2 : 1;
        mv_format = (*motion_type == 2);
    } else {
        motion_vector_count = (*motion_type == 2) ? 2 : 1;
        mv_format = 0;
    }
    dmv = (*motion_type == 3);
    mvscale = (mv_format == 0 && picture_structure == 3);
    *dct_type = (picture_structure == 3 && !frame_pred_frame_dct && (*macroblock_type & 3)) ? _getBits(1) : 0;

    if (*macroblock_type & 0x10) {
        quantizer_scale_code = _getBits(5);
    }
    if ((*macroblock_type & 8) || ((*macroblock_type & 1) && concealment_motion_vectors)) {
        if (MPEG2_Flag) {
            _motionVectors(PMV, dmvector, mvfs, 0, motion_vector_count, mv_format, f_code[0][0] - 1, f_code[0][1] - 1, dmv, mvscale);
        } else {
            _motionVector(PMV[0][0], dmvector, forward_f_code - 1, forward_f_code - 1, 0, 0, full_pel_forward_vector);
        }
    }
    if (Fault_Flag) {
        return 0;
    }
    if (*macroblock_type & 4) {
        if (MPEG2_Flag) {
            _motionVectors(PMV, dmvector, mvfs, 1, motion_vector_count, mv_format, f_code[1][0] - 1, f_code[1][1] - 1, 0, mvscale);
        } else {
            _motionVector(PMV[0][1], dmvector, backward_f_code - 1, backward_f_code - 1, 0, 0, full_pel_backward_vector);
        }
    }
    if (Fault_Flag) {
        return 0;
    }
    if ((*macroblock_type & 1) && concealment_motion_vectors) {
        _flushBuffer(1);
    }
    if (*macroblock_type & 3) {
        e = &_sceMpegMbSlots.slot[_sceMpegMbSlots.cur];
        *(volatile u32 *)0x1000B010 = (e->blockBuf & 0x0FFFFFFF) | 0x80000000;
        *(volatile u32 *)0x1000B020 = 0x30;
        *(volatile u32 *)0x1000B000 = 0x100;
        _sceMpegIpuWait();
        c = ((*macroblock_type & 1) << 27) | (quantizer_scale_code << 16);
        dcr = (_sceMpegDcReset << 26) | 0x20000000;
        _sceMpegIpuCmd(c | dcr | (*dct_type << 25));
    } else {
        _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].skipped = 1;
    }
    _sceMpegDcReset = 0;
    if (Fault_Flag) {
        return 0;
    }
    if (!(*macroblock_type & 1)) {
        _sceMpegDcReset = 1;
    }
    if ((*macroblock_type & 1) && !concealment_motion_vectors) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
    }
    if (picture_coding_type == 2 && !(*macroblock_type & 9)) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        if (picture_structure == 3) {
            *motion_type = 2;
        } else {
            *motion_type = 1;
            mvfs[0][0] = (picture_structure == 2);
        }
    }
    return 1;
}

void _decodeMotionVector(s32 *pred, s32 r_size, s32 motion_code, s32 motion_residual, s32 full_pel_vector) {
    s32 lim, vec;

    lim = 16 << r_size;
    vec = full_pel_vector ? (*pred >> 1) : (*pred);
    if (motion_code > 0) {
        vec += ((motion_code - 1) << r_size) + motion_residual + 1;
        if (vec >= lim)
            vec -= lim + lim;
    } else if (motion_code < 0) {
        vec -= ((-motion_code - 1) << r_size) + motion_residual + 1;
        if (vec < -lim)
            vec += lim + lim;
    }
    *pred = full_pel_vector ? (vec << 1) : vec;
}

void _motionVectors(s32 PMV[2][2][2], s32 *dmvector, s32 motion_vertical_field_select[2][2], s32 s, s32 motion_vector_count, s32 mv_format, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale) {
    if (motion_vector_count == 1) {
        if (mv_format == 0 && !dmv) {
            motion_vertical_field_select[1][s] = motion_vertical_field_select[0][s] = _getBits(1);
        }
        _motionVector(PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        PMV[1][s][0] = PMV[0][s][0];
        PMV[1][s][1] = PMV[0][s][1];
    } else {
        motion_vertical_field_select[0][s] = _getBits(1);
        _motionVector(PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        motion_vertical_field_select[1][s] = _getBits(1);
        _motionVector(PMV[1][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
    }
}

s32 _getDmvector(void);
void _motionVector(s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale, s32 full_pel_vector) {
    s32 motion_code, motion_residual;

    motion_code = _sceMpegIpuVdec(2);
    motion_residual = (h_r_size != 0 && motion_code != 0) ? _getBits(h_r_size) : 0;
    _decodeMotionVector(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);
    if (dmv)
        dmvector[0] = _getDmvector();

    motion_code = _sceMpegIpuVdec(2);
    motion_residual = (v_r_size != 0 && motion_code != 0) ? _getBits(v_r_size) : 0;
    if (mvscale)
        PMV[1] >>= 1;
    _decodeMotionVector(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);
    if (mvscale)
        PMV[1] <<= 1;
    if (dmv)
        dmvector[1] = _getDmvector();
}
