#include "common.h"
#include "battle.h"

extern void BattleFree(void *);
extern void func_00132630(void *);
extern void func_00132D48(void *);
extern void *D_16F528;

void func_00132410(void) {
    f32 temp_f0;
    s32 temp_v0;
    s32 var_s1;
    void **var_s0;
    void *temp_a0;
    void *temp_v0_2;
    void *temp_v1;
    var_s1 = 7;
    var_s0 = &D_16F528;
    do {
        temp_v1 = *var_s0;
        var_s1 -= 1;
        if (temp_v1 != 0) {
            if ((*((s32 *) (((u8 *) temp_v1) + 0))) < 3) {
                func_00132630(temp_v1);
            } else {
                func_00132D48(temp_v1);
            }
            temp_a0 = *var_s0;
            temp_v0 = (*((s32 *) (((u8 *) temp_a0) + 8))) + 1;
            *((s32 *) (((u8 *) temp_a0) + 8)) = temp_v0;
            if (temp_v0 >= 0xE0) {
                temp_f0 = (*((f32 *) (((u8 *) temp_a0) + 0xC))) - 0.03125f;
                *((f32 *) (((u8 *) temp_a0) + 0xC)) = temp_f0;
                if (temp_f0 <= 0.0f) {
                    temp_v0_2 = *((void **) (((u8 *) temp_a0) + 0x20));
                    if (temp_v0_2 != 0) {
                        BattleFree(temp_v0_2);
                    }
                    BattleFree(*var_s0);
                    *var_s0 = 0;
                }
            }
        }
        var_s0 += 0x1;
    }
    while (var_s1 >= 0);
}

typedef struct {
    s32 kind;
    u8 pad4[8];
    f32 glow;
} Effect1324E8;

extern Effect1324E8 *D_0016F528[8];
extern void func_00132948(Effect1324E8 *);
extern void func_00132E38(Effect1324E8 *);

#define mSetMode(a) (*(void (**)(s32))0x100594)(a)
#define mSetColour(c) (*(void (**)(f32 *))0x100980)(c)

/* Draws the eight effects, brightening those whose glow is under 1. */
void func_001324E8(void) {
    f32 colour[4];
    s32 i;
    Effect1324E8 **effect;

    for (i = 7, effect = D_0016F528; i >= 0; i--, effect++) {
        if (*effect != NULL) {
            if ((*effect)->glow < 1.0f) {
                mSetMode(0x920);
                (*(void (**)(u32, s32))0x10097C)(0xFFFFFFFF, 0x800);
                colour[0] = (*effect)->glow - 1.0f;
                colour[1] = colour[2] = colour[3] = 0.0f;
                mSetColour(colour);
            } else {
                mSetMode(0x100);
            }
            if ((*effect)->kind < 3) {
                func_00132948(*effect);
            } else {
                func_00132E38(*effect);
            }
        }
    }
    colour[0] = colour[1] = colour[2] = colour[3] = 1.0f;
    mSetColour(colour);
    mSetMode(0x100);
}
