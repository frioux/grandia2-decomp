/* Parked: score 10392. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 __divdf3(s32, s64);
extern s32 __extendsfdf2(f32);
extern s32 __fixdfsi(s32);
extern s32 __muldf3(s32, s64);
extern s32 BtlCircleSegIntersect(s32 *, f32 *, f32 *);
extern void func_00129750(u8 *, s32, s32);
extern s32 D_00161B18;
extern s64 D_00167BD0;

s32 BtlPathAvoidHeading(void *arg0, void *arg1, s32 arg2, f32 fparg0) {
    u8 sp[112];
    s32 sp34;
    s32 sp38;
    s32 sp3C;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp4C;
    s32 sp50;
    f32 sp60;
    f32 sp64;
    f32 sp68;
    s32 *var_s3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f12_4;
    f32 temp_f12_5;
    f32 temp_f12_6;
    f32 temp_f2;
    f32 var_f20;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s6;
    s32 var_v0;
    s32 var_v1_4;
    u8 *temp_s2;
    u8 *var_a0;
    u8 *var_a0_2;
    u8 *var_a0_3;
    u8 *var_s2;
    u8 *var_v1;
    u8 *var_v1_2;
    u8 *var_v1_3;
    u8 temp_v0_2;
    u8 temp_v0_3;
    var_s6 = 0x14;
    temp_f0 = (*((f32 *) (((u8 *) arg1) + 0))) - (*((f32 *) (((u8 *) arg0) + 0x80)));
    sp34 = __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*((f32 (**)()) atan2fSlot))((*((f32 *) (((u8 *) arg1) + 0))) - (*((f32 *) (((u8 *) arg0) + 0x80))), (*((f32 *) (((u8 *) arg1) + 8))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_00167BD0)) & 0xFFFF;
    temp_f12 = (*((f32 *) (((u8 *) arg1) + 8))) - (*((f32 *) (((u8 *) arg0) + 0x88)));
    if ((*((f32 (**)()) njSqrtSlot))((temp_f0 * temp_f0) + (temp_f12 * temp_f12)) <= fparg0) {
        return sp34 + 0x40000;
    }
    var_a0 = sp;
    var_s1 = 0xB;
    sp3C = 0x10000;
    sp38 = 0;
    do {
        *var_a0 = (arg2 >> 1) & 1;
        var_s1 -= 1;
        var_a0 += 1;
    }
    while (var_s1 >= 0);
    var_s1_2 = 7;
    do {
        *var_a0 = 0;
        var_s1_2 -= 1;
        var_a0 += 1;
    }
    while (var_s1_2 >= 0);
    *(sp + (*((s32 *) (((u8 *) arg0) + 0)))) = 0;
    var_s3 = &D_00161B18;
    var_f20 = 99999.9f;
    var_s1_3 = 0;
    var_s2 = sp;
    sp40 = *((f32 *) (((u8 *) sp) + 0x28));
    sp48 = *((f32 *) (((u8 *) arg1) + 0));
    sp44 = *((f32 *) (((u8 *) sp) + 0x2C));
    sp4C = *((f32 *) (((u8 *) arg1) + 8));
    do {
        var_v1 = sp + var_s1_3;
        if ((((*((s32 *) (((u8 *) var_s3) + 0x48))) >= 2) && (!((*((s32 *) (((u8 *) var_s3) + 0x64))) & 4))) && ((var_v1 = var_s2, (*var_s2) != 0))) {
            temp_f0_2 = (*((f32 *) (((u8 *) var_s3) + 0x80))) - (*((f32 *) (((u8 *) sp) + 0x28)));
            temp_f12_2 = (*((f32 *) (((u8 *) var_s3) + 0x88))) - (*((f32 *) (((u8 *) sp) + 0x2C)));
            temp_f2 = *((f32 *) (((u8 *) var_s3) + 0x70));
            if ((*((s32 (**)()) njSqrtSlot))((temp_f0_2 * temp_f0_2) + (temp_f12_2 * temp_f12_2)) <= (temp_f2 + (*((f32 *) (((u8 *) sp) + 0x30))))) {
                *var_s2 = 2;
            }
            sp60 = *((f32 *) (((u8 *) var_s3) + 0x80));
            sp64 = *((f32 *) (((u8 *) var_s3) + 0x88));
            sp68 = temp_f2 + (*((f32 *) (((u8 *) sp) + 0x30)));
            temp_v0 = BtlCircleSegIntersect(&sp50, &sp60, &sp40);
            if (temp_v0 == 1) {
                *var_s2 = 0;
            } else
                if ((temp_v0 > 0) && (temp_v0 < 4)) {
                temp_f0_3 = (*((s32 *) (sp + 0x58))) - (*((f32 *) (((u8 *) arg1) + 0)));
                temp_f12_3 = (*((s32 *) (sp + 0x5C))) - (*((f32 *) (((u8 *) arg1) + 8)));
                if ((*((s32 (**)()) njSqrtSlot))((temp_f0_3 * temp_f0_3) + (temp_f12_3 * temp_f12_3)) <= fparg0) {
                    *var_s2 = 0;
                } else {
                    temp_f0_4 = (*((s32 *) (sp + 0x58))) - (*((f32 *) (((u8 *) sp) + 0x28)));
                    temp_f12_4 = (*((s32 *) (sp + 0x5C))) - (*((f32 *) (((u8 *) sp) + 0x2C)));
                    if ((*((s32 (**)()) njSqrtSlot))((temp_f0_4 * temp_f0_4) + (temp_f12_4 * temp_f12_4)) < var_f20) {
                        var_s6 = var_s1_3;
                        temp_f0_5 = (*((s32 *) (sp + 0x58))) - (*((f32 *) (((u8 *) sp) + 0x28)));
                        temp_f12_5 = (*((s32 *) (sp + 0x5C))) - (*((f32 *) (((u8 *) sp) + 0x2C)));
                        var_f20 = (*((s32 (**)()) njSqrtSlot))((temp_f0_5 * temp_f0_5) + (temp_f12_5 * temp_f12_5));
                    }
                }
            }
        } else {
            *var_v1 = 0;
        }
        var_s1_3 += 1;
        var_s2 += 1;
        var_s3 += 149;
    }
    while (var_s1_3 < 0xC);
    temp_s2 = sp + 0x14;
    if (var_s6 >= 0x14) {
        return *((s32 *) (((u8 *) sp) + 0x34));
    }
    var_a0_2 = sp;
    var_v1_2 = temp_s2;
    temp_s3 = var_s6 < 0xC;
    var_s1_4 = 0x13;
    do {
        temp_v0_2 = *var_a0_2;
        var_s1_4 -= 1;
        var_a0_2 += 1;
        *var_v1_2 = temp_v0_2;
        var_v1_2 += 1;
    }
    while (var_s1_4 >= 0);
    if (temp_s3 != 0) {
        func_00129750(sp, var_s6, 0);
    }
    var_a0_3 = temp_s2;
    var_v1_3 = sp;
    var_s1_5 = 0x13;
    do {
        temp_v0_3 = *var_a0_3;
        var_s1_5 -= 1;
        var_a0_3 += 1;
        *var_v1_3 = temp_v0_3;
        var_v1_3 += 1;
    }
    while (var_s1_5 >= 0);
    if (temp_s3 != 0) {
        func_00129750(sp, var_s6, 1);
    }
    temp_a0 = *((s32 *) (((u8 *) sp) + 0x38));
    if (temp_a0 > 0x8000) {
        temp_v1 = *((s32 *) (((u8 *) sp) + 0x3C));
        if (temp_v1 > 0x7FFF) {
            var_v0 = ((*((s32 *) (((u8 *) sp) + 0x34))) + temp_v1) - 0x1000;
            goto block_53;
        }
        return (*((s32 *) (((u8 *) sp) + 0x34))) + 0x10000;
    }
    if ((*((s32 *) (((u8 *) sp) + 0x3C))) <= 0x7FFF) {
        var_v0 = ((*((s32 *) (((u8 *) sp) + 0x34))) + temp_a0) + 0x1000;
    } else {
        temp_f0_6 = *((f32 *) (((u8 *) arg0) + 0x80));
        temp_f12_6 = *((f32 *) (((u8 *) arg0) + 0x88));
        if (((*((s32 (**)()) njSqrtSlot))(*((f32 *) (&temp_a0)), (temp_f0_6 * temp_f0_6) + (temp_f12_6 * temp_f12_6)) + (*((f32 *) (((u8 *) arg0) + 0x70)))) > 810.0f) {
            temp_a0_2 = *((s32 *) (((u8 *) sp) + 0x3C));
            temp_v1_2 = *((s32 *) (((u8 *) sp) + 0x38));
            temp_v0_4 = *((s32 *) (((u8 *) sp) + 0x34));
            if (temp_v1_2 < (0x10000 - temp_a0_2)) {
                var_v0 = (temp_v0_4 + temp_v1_2) + 0x1000;
            } else {
                var_v0 = (temp_v0_4 + temp_a0_2) - 0x1000;
            }
        } else {
            temp_a0_3 = *((s32 *) (((u8 *) sp) + 0x34));
            temp_a2 = *((s32 *) (((u8 *) arg0) + 0xA8));
            temp_a3 = temp_a0_3 + (*((s32 *) (((u8 *) sp) + 0x38)));
            var_a1 = (temp_a3 - temp_a2) & 0xFFFF;
            if (var_a1 > 0x8000) {
                var_a1 = 0x10000 - var_a1;
            }
            temp_a0_4 = temp_a0_3 + (*((s32 *) (((u8 *) sp) + 0x3C)));
            var_v1_4 = (temp_a0_4 - temp_a2) & 0xFFFF;
            if (var_v1_4 > 0x8000) {
                var_v1_4 = 0x10000 - var_v1_4;
            }
            var_v0 = temp_a3 + 0x1000;
            if (var_a1 >= var_v1_4) {
                var_v0 = temp_a0_4 - 0x1000;
            }
        }
    }
    block_53:
    return var_v0 & 0xFFFF;
}
