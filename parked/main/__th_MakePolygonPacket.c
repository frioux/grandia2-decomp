/* score 11616: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"

#pragma oldas
s32 fptoui(f32);
s32 gsGetZbufPage(s32, s32 *);
s32 vifDirectSend(s32 *, s32);
s32 thTexBindFlags(s32, s32, s32, s32);
s32 thFloatToFixed4();
s32 th_alphablend(void *, void *, s32, void *);
s32 thTexBind(void *, s32 *, void *, s32);
s32 scePrintf(s32 *, s32, s32);
extern s32 njScreen;
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern u32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 thPacketBuffer;
extern void *thPacketTexId;
extern s32 thPacketClutId;

void __th_MakePolygonPacket(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 sp[0x400];
    s32 sp0;
    s32 sp4;
    f32 var_f1;
    f32 var_f21;
    f32 var_f22;
    f32 var_f2;
    f32 var_f3;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_a3_3;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_t0;
    s32 temp_t1;
    s32 temp_v0;
    s32 temp_v0_9;
    s32 temp_v1_5;
    s32 var_a0;
    s64 var_a0_2;
    s32 var_a0_3;
    s32 var_a2;
    s32 var_a3;
    s32 var_s3;
    s32 var_s4;
    s32 var_t0;
    s32 var_v1;
    s64 *temp_v1_2;
    s64 temp_v0_3;
    s64 var_s2;
    u8 temp_a2_2;
    u32 temp_t2;
    u32 var_a1;
    u32 var_a2_2;
    void *temp_a1;
    void *temp_a3_2;
    void *temp_s0;
    void *temp_v0_2;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v1;
    void *temp_v1_3;
    void *temp_v1_4;
    temp_t1 = (arg3 >> 0x18) & 0xF;
    temp_t2 = ((u32) arg3) >> 0x1C;
    temp_s1 = 0;
    var_s4 = 0;
    temp_s3 = (arg3 >> 1) & 1;
    sp4 = 1;
    temp_a3 = (arg3 >> 0xA) & 1;
    sp0 = 0;
    if (temp_t2 == njBlendSrcMode) {
        if (temp_t1 != njBlendDstMode) {
            goto block_4;
        }
    } else {
        block_4:
        njBlendSrcMode = temp_t2;
        njBlendDstMode = temp_t1;
    }
    if (arg0 != ((void *) 0)) {
        if (arg0 != thPacketTexId) {
            thPacketTexId = arg0;
            thPacketClutId = temp_s1;
            var_a2 = 0;
        } else
            if ((*((s32 *) (((s8 *) arg0) + 0x34))) != 0) {
            var_a2 = -1;
        } else {
            var_a2 = 1;
            if (temp_s1 != 0xFFFFFFFF) {
                var_a2 = ((thPacketClutId ^ temp_s1) != 0) ? (0x4) : (1);
            }
            thPacketClutId = temp_s1;
        }
        if (var_a2 != (-1)) {
            thTexBindFlags(temp_s3, temp_a3, var_a2, temp_a3);
            var_v1 = 4;
            if (thTexBind(arg0, &thPacketBuffer, sp, temp_s1) != 0) {
                goto block_20;
            }
        } else {
            goto block_19;
        }
    } else {
        sp4 = 0;
        block_19:
        var_v1 = 4;
        block_20:
        if (temp_s3 != 0) {
            var_v1 = 5;
            var_s4 = 1;
        }
        temp_v1 = (sp0 * 0x10) + (&thPacketBuffer);
        *((s64 *) (((s8 *) temp_v1) + 0)) = (s64) (((arg3 & 0x1840) ? (var_v1 + 1) : (var_v1)) | (0x8000 << 0x2D));
        *((s64 *) (((s8 *) temp_v1) + 8)) = 0xE;
        *((s64 *) (((s8 *) temp_a1) + 8)) = 0x47;
        temp_a1 = ((sp0 + 1) * 0x10) + (&thPacketBuffer);
        *((s64 *) (((s8 *) temp_a1) + 0)) = 0x5000D;
        sp0 = temp_v0;
        temp_a2 = sp0 + 3;
        temp_a3_2 = ((sp0 + 2) * 0x10) + (&thPacketBuffer);
        *((s64 *) (((s8 *) temp_a3_2) + 0)) = 1;
        *((s64 *) (((s8 *) temp_a3_2) + 8)) = 0x1A;
        sp0 = temp_a2;
        th_alphablend((temp_a2 * 0x10) + (&thPacketBuffer), temp_a1, temp_a2, temp_a3_2);
        var_a0 = sp0;
        temp_v0 = var_a0 + 1;
        if (temp_s3 != 0) {
            temp_v0_2 = (temp_v0 * 0x10) + (&thPacketBuffer);
            var_a0 += 2;
            *((s64 *) (((s8 *) temp_v0_2) + 8)) = 0x4A;
            var_s2 = 1;
            *((s64 *) (((s8 *) temp_v0_2) + 0)) = 0;
            sp0 = var_a0;
        } else {
            var_s2 = 0;
        }
        *((s64 *) (((s8 *) ((sp0 * 0x10) + (&thPacketBuffer))) + 8)) = 0x4E;
        temp_v0_3 = gsGetZbufPage(var_a0, &thPacketBuffer) | ((var_s2 << 0x20) | 0x3A000000);
        temp_a3_3 = temp_t0 + 1;
        temp_v1_2 = (temp_t0 * 0x10) + (&thPacketBuffer);
        sp0 = temp_a3_3;
        temp_t0 = sp0;
        *temp_v1_2 = temp_v0_3;
        if (arg3 & 0x40) {
            temp_v0_4 = (temp_a3_3 * 0x10) + (&thPacketBuffer);
            *((s64 *) (((s8 *) temp_v0_4) + 8)) = 8;
            *((s64 *) (((s8 *) temp_v0_4) + 0)) = 0;
            sp0 = temp_t0 + 2;
        } else
            if (arg3 & 0x1800) {
            temp_v1_3 = (temp_a3_3 * 0x10) + (&thPacketBuffer);
            *((s64 *) (((s8 *) temp_v1_3) + 0)) = (s64) ((((!(arg3 & 0x1000)) ? (0) : (1)) * 4) | ((!(arg3 & 0x800)) ? (0) : (1)));
            *((s64 *) (((s8 *) temp_v1_3) + 8)) = 8;
            sp0 = temp_t0 + 2;
        }
        var_a0_2 = 5;
        if (!(arg3 & 1)) {
            var_a0_2 = 6;
            if (!(arg3 & 4)) {
                var_a0_2 = 1;
                if (!(arg3 & 8)) {
                    var_a0_2 = 2;
                    if (!(arg3 & 0x10)) {
                        var_a0_2 = (arg3 & 0x20) ? (3) : (4);
                    }
                }
            }
        }
        var_s3 = 0;
        temp_v1_4 = (sp0 * 0x10) + (&thPacketBuffer);
        *((s64 *) (((s8 *) temp_v1_4) + 8)) = 0x512;
        *((s64 *) (((s8 *) temp_v1_4) + 0)) = (s64) (((arg2 | 0x8000) | (0xC000 << 0x2E)) | (((((sp4 * 0x10) | 8) | (var_a0_2 | (var_s4 << 6))) << 0x2F) | (0x8000 << 0x1F)));
        sp0 += 1;
        if (arg2 > 0) {
            do {
                if (sp4 != 0) {
                    temp_v0_5 = (var_s3 * 0x18) + arg1;
                    var_a1 = *((u32 *) (((s8 *) temp_v0_5) + 0x14));
                    var_f3 = *((f32 *) (((s8 *) temp_v0_5) + 0));
                    var_f21 = *((f32 *) (((s8 *) temp_v0_5) + 4));
                    var_f22 = *((f32 *) (((s8 *) temp_v0_5) + 8));
                    var_f2 = *((f32 *) (((s8 *) temp_v0_5) + 0xC));
                    var_f1 = *((f32 *) (((s8 *) temp_v0_5) + 0x10));
                } else {
                    var_f1 = 0.0f;
                    temp_v0_6 = (var_s3 * 0x10) + arg1;
                    var_f2 = 0.0f;
                    var_f3 = *((f32 *) (((s8 *) temp_v0_6) + 0));
                    var_f21 = *((f32 *) (((s8 *) temp_v0_6) + 4));
                    var_f22 = *((f32 *) (((s8 *) temp_v0_6) + 8));
                    var_a1 = *((u32 *) (((s8 *) temp_v0_6) + 0xC));
                }
                temp_v0_7 = (sp0 * 0x10) + (&thPacketBuffer);
                sp0 += 1;
                *((f32 *) (((s8 *) temp_v0_7) + 0xC)) = 1.0f;
                *((f32 *) (((s8 *) temp_v0_7) + 0)) = var_f2;
                *((f32 *) (((s8 *) temp_v0_7) + 4)) = var_f1;
                *((f32 *) (((s8 *) temp_v0_7) + 8)) = 1.0f;
                if (sp4 != 0) {
                    var_a0_3 = (var_a1 >> 1) & 0x7F;
                    var_a3 = (var_a1 >> 0x11) & 0x7F;
                    var_t0 = (var_a1 >> 9) & 0x7F;
                    temp_a2_2 = var_a1 >> 0x18;
                    if (temp_a2_2 == 0x80) {
                        var_a2_2 = 0x7F;
                    } else {
                        var_a2_2 = temp_a2_2 & 0x7F;
                    }
                } else {
                    var_a3 = (var_a1 >> 0x10) & 0xFF;
                    var_a0_3 = var_a1 & 0xFF;
                    var_t0 = (var_a1 >> 8) & 0xFF;
                    var_a2_2 = var_a1 >> 0x19;
                }
                var_s3 += 1;
                temp_v0_8 = (sp0 * 0x10) + (&thPacketBuffer);
                temp_v1_5 = sp0 + 1;
                *((u32 *) (((s8 *) temp_v0_8) + 0xC)) = var_a2_2;
                *((s32 *) (((s8 *) temp_v0_8) + 0)) = var_a3;
                *((s32 *) (((s8 *) temp_v0_8) + 4)) = var_t0;
                *((s32 *) (((s8 *) temp_v0_8) + 8)) = var_a0_3;
                *((s32 *) (((s8 *) temp_s0) + 4)) = thFloatToFixed4(var_f21 + (((((f32) njDisplayOffsetY) + 2048.0f) - 480.0f) + (*((f32 *) (((s8 *) (&njScreen)) + 0x10)))));
                sp0 = temp_v1_5;
                *((temp_v1_5 * 0x10) + (&thPacketBuffer)) = thFloatToFixed4((f32) var_a0_3, &thPacketBuffer, var_a2_2, var_a3, var_f3 + (((((f32) njDisplayOffsetX) + 2048.0f) - 640.0f) + (*((f32 *) (((s8 *) (&njScreen)) + 0xC)))));
                temp_s0 = (sp0 * 0x10) + (&thPacketBuffer);
                temp_v0_9 = fptoui(var_f22);
                *((s32 *) (((s8 *) temp_s0) + 0xC)) = 1;
                *((s32 *) (((s8 *) temp_s0) + 8)) = temp_v0_9;
                sp0 += 1;
            }
            while (var_s3 < arg2);
        }
        if (sp0 >= 0xBB9) {
            scePrintf(STR_003FDFE8, sp0, 0xBB8);
            loop_47:
            goto loop_47;
        }
        vifDirectSend(&thPacketBuffer, sp0);
    }
}
