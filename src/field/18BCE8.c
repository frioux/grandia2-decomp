#include "common.h"

extern s32 D_00236BC8;
extern void func_0018B8E8(s32 *, s32, f32);
extern void func_0018BB60(void *, s32, f32);
extern s32 func_001DB870(void);
extern s32 func_001DB880(s32);

void func_0018BCE8(void) {
    s32 *temp_v0_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s0;
    if (D_00236BC8 != 0) {
        var_s0 = 0;
        temp_v0 = func_001DB870();
        if (temp_v0 > 0) {
            do {
                temp_v0_2 = func_001DB880(var_s0);
                temp_v1 = *temp_v0_2;
                if (temp_v1 == 1) {
                    func_0018B8E8((s32 *) (((u8 *) temp_v0_2) + 4), 0x88404040, 200.0f);
                } else
                    if (temp_v1 == 2) {
                    func_0018BB60((s32 *) (((u8 *) temp_v0_2) + 4), 0x88404040, 200.0f);
                }
                var_s0 += 1;
            }
            while (var_s0 < temp_v0);
        }
    }
}
