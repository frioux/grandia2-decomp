#include "common.h"

extern void *func_001FF050();
extern void func_00202F70(void *, s16 *, s32);

void func_001D56C0(void *arg0) {
    s16 *var_a1;
    s32 temp_a2;
    s32 var_a0;
    short new_var;
  do { new_var = 0x10; } while (0);
    if (arg0 == 0) {
        return;
    }
    if ((*((u16 *) (((u8 *) arg0) + 8))) & new_var) {
        void *temp_v0;
        temp_v0 = func_001FF050();
        var_a0 = 0;
        temp_a2 = *((s32 *) (((u8 *) temp_v0) + 0x48));
        var_a1 = temp_v0 + (*((s32 *) (((u8 *) temp_v0) + 0x4C)));
        loop_3:
        if (var_a0 < temp_a2) {
            var_a0 += 1;
            if ((*var_a1) != (*((s16 *) (((u8 *) arg0) + 2)))) {
                var_a1 += 60;
                goto loop_3;
            }
            func_00202F70(arg0, var_a1, temp_a2);
        }
    }
}
