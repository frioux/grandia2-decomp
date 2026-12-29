/* score 8109 - compiling draft, structure and types not yet matched */
#pragma nosched
#include "common.h"
#include "slots.h"

extern s64 D_00245310;
extern s64 D_00245318;
extern void AnglesToVec();

void ParticleUpdateFromEmitter(u8 *arg0, u8 *arg1) {
    u8 sp[16];
    f32 sp0;
    f32 sp4;
    f32 sp8;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f25;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    s16 var_a1;
    s32 temp_s4;
    s64 temp_s0;
    s64 temp_s0_2;
    s64 temp_s1;
    s64 temp_s1_2;
    u8 *var_v1;

    if (!((*(u16 *)((u8 *)(arg1) + 4)) & 0x20)) {
        temp_f12 = (*(f32 *)((u8 *)(arg0) + 0x14));
        var_f0 = 0.0f;
        temp_f23 = (*(f32 *)((u8 *)(arg0) + 0xC));
        temp_f24 = (*(f32 *)((u8 *)(arg0) + 0x10));
        if (temp_f12 != 0.0f) {
            var_f0 = 6.283f / temp_f12;
        }
        temp_f25 = (f32) (*(s32 *)((u8 *)(arg0) + 8));
        temp_f12_2 = (*(f32 *)((u8 *)(arg0) + 0x20));
        temp_f24_2 = (*(f32 *)((u8 *)(arg0) + 0x1C));
        temp_f22 = temp_f23 + (temp_f24 * cosf(var_f0 * temp_f25));
        temp_f23_2 = (*(f32 *)((u8 *)(arg0) + 0x18));
        if (temp_f12_2 == 0.0f) {
            var_f0_2 = 0.0f;
        } else {
            var_f0_2 = 6.283f / temp_f12_2;
        }
        temp_s0 = 0x81E0 << 0x2F;
        temp_s1 = D_00245310;
        temp_f21 = (*(s32 (**)())cosfSlot)(var_f0_2 * temp_f25);
        temp_f20 = (f32) ((s32) (((((((double) (temp_f23_2))) * ((s32) temp_s0))) / ((s32) temp_s1))));
        temp_f12_3 = (*(f32 *)((u8 *)(arg0) + 0x2C));
        temp_f23_3 = (*(f32 *)((u8 *)(arg0) + 0x24));
        temp_s4 = (s32) (temp_f20 + ((f32) ((s32) (((((((double) (temp_f24_2))) * ((s32) temp_s0))) / ((s32) temp_s1)))) * temp_f21));
        temp_f24_3 = (*(f32 *)((u8 *)(arg0) + 0x28));
        if (temp_f12_3 == 0.0f) {
            var_f0_3 = 0.0f;
        } else {
            var_f0_3 = 6.283f / temp_f12_3;
        }
        temp_s0_2 = 0x81E0 << 0x2F;
        temp_s1_2 = D_00245318;
        temp_f21_2 = (*(s32 (**)())cosfSlot)(var_f0_3 * temp_f25);
        temp_f20_2 = (f32) ((s32) (((((((double) (temp_f23_3))) * ((s32) temp_s0_2))) / ((s32) temp_s1_2))));
        AnglesToVec(sp, temp_s4, (s32) (temp_f20_2 + ((f32) ((s32) (((((((double) (temp_f24_3))) * ((s32) temp_s0_2))) / ((s32) temp_s1_2)))) * temp_f21_2)));
        var_a1 = (*(s16 *)((u8 *)(arg1) + 0xC));
        sp0 = -sp0;
        sp4 = -sp4;
        sp8 = -sp8;
        if (var_a1 > 0) {
            var_v1 = (*(void **)((u8 *)(arg1) + 0xBC));
            do {
                if ((*(u8 *)((u8 *)(var_v1) + 0)) & 1) {
                    if ((*(s16 *)((u8 *)(arg0) + 6)) == 0) {
                        (*(f32 *)((u8 *)(var_v1) + 4)) = (f32) ((*(f32 *)((u8 *)(var_v1) + 4)) + (temp_f22 * sp0));
                        (*(f32 *)((u8 *)(var_v1) + 8)) = (f32) ((*(f32 *)((u8 *)(var_v1) + 8)) + (temp_f22 * sp4));
                        (*(f32 *)((u8 *)(var_v1) + 0xC)) = (f32) ((*(f32 *)((u8 *)(var_v1) + 0xC)) + (temp_f22 * sp8));
                    } else {
                        (*(f32 *)((u8 *)(var_v1) + 0x10)) = (f32) ((*(f32 *)((u8 *)(var_v1) + 0x10)) + (temp_f22 * sp0));
                        (*(f32 *)((u8 *)(var_v1) + 0x14)) = (f32) ((*(f32 *)((u8 *)(var_v1) + 0x14)) + (temp_f22 * sp4));
                        (*(f32 *)((u8 *)(var_v1) + 0x18)) = (f32) ((*(f32 *)((u8 *)(var_v1) + 0x18)) + (temp_f22 * sp8));
                    }
                }
                var_a1 -= 1;
                var_v1 += 0x24;
            } while (var_a1 != 0);
        }
    }
}
