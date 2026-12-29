#include "common.h"
#include "slots.h"

extern void func_00228A68(s32);
extern void func_00229428(s32, s32);
extern void *gParticleEmitterList;
extern s32 *gParticleList;
extern s32 ParticleEmitterGet();
extern s32 ParticleGet(s16);
extern void func_002290D8(s32, s32);

void func_002288A0(void) {
}

void ParticleDrawAll(void) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s1_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s2;
    temp_s1_2 = *((s32 *) (((u8 *) gParticleEmitterList) + 0));
    var_s0 = 0;
    if (temp_s1_2 > 0) {
        do {
            (*((s32 (**)()) njPushMatrixExSlot))();
            temp_a0 = var_s0 * 0xC0;
            var_s0 += 1;
            func_00228A68((*((s32 *) (((u8 *) gParticleEmitterList) + 4))) + temp_a0);
            (*((s32 (**)()) njPopMatrixExSlot))();
        }
        while (var_s0 < temp_s1_2);
    }
    temp_s1_2 = *((s32 *) (((u8 *) gParticleList) + 0));
    var_s0_2 = 0;
    if (temp_s1_2 > 0) {
        var_s2 = 0;
        do {
            temp_a0_2 = var_s0_2;
            var_s0_2 += 1;
            func_00229428(temp_a0_2, (*((s32 *) (((u8 *) gParticleList) + 4))) + var_s2);
            var_s2 += 0x30;
        }
        while (var_s0_2 < temp_s1_2);
    }
}

void func_00228980(s32 arg0, s32 arg1) {
    s16 *var_s2;
    s16 temp_a0;
    int new_var2; /* matching quirk */
    s32 temp_s4;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;
    int new_var3; /* matching quirk */
    s32 var_s1;
    temp_v0 = ParticleEmitterGet();
    if ((temp_v0 != 0)) {
        var_s0 = 0;
        new_var2 = 0;
        if (arg1 > new_var2) {
            do {
                func_00228A68(temp_v0);
                temp_s4 = *gParticleList;
                var_s2 = temp_v0 + 0x12;
                var_s1 = new_var2;
                new_var3 = 0;
                if (temp_s4 > new_var3) {
                    do {
                        temp_a0 = *var_s2;
                        var_s2 += 1;
                        if (temp_a0 != (-1)) {
                            temp_v0_2 = ParticleGet(temp_a0);
                            if (temp_v0_2 != 0) {
                                func_002290D8(temp_v0_2, temp_v0);
                            }
                        }
                        var_s1 += 1;
                    }
                    while (var_s1 < temp_s4);
                    var_s0 += 1;
                } else {
                    var_s0 += 1;
                }
            }
            while (var_s0 < arg1);
        }
    }
}
