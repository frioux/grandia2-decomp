#include "common.h"

extern void func_0010F570(void *);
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
                        func_0010F570(temp_v0_2);
                    }
                    func_0010F570(*var_s0);
                    *var_s0 = 0;
                }
            }
        }
        var_s0 += 0x1;
    }
    while (var_s1 >= 0);
}
