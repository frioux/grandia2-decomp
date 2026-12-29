#include "common.h"

extern s32 gMenuWindowSlots;

s32 MenuWindowAdd(s32 arg0, s32 arg1, s32 arg2, f32 fparg0) {
    s32 *var_a3;
    u8 *new_var;
    s32 var_t0;
    s32 *new_var2;
    s32 var_v1;
    var_t0 = 0;
    new_var2 = &gMenuWindowSlots;
    var_a3 = new_var2;
    if (gMenuWindowSlots != 0) {
        loop_1:
        var_t0 += 1;
        var_v1 = var_t0 < 4;
        var_a3 += 7;
        if (var_v1 != 0) {
            if ((*var_a3) == 0) {
  do { } while (0);
                goto block_5;
            }
            goto loop_1;
        }
        return 0;
    }
    var_v1 = 1;
    block_5:
    if (var_v1 == 0) {
        return 0;
    }
    *((s32 *) (((u8 *) var_a3) + 0)) = arg0;
    *((s32 *) (((u8 *) var_a3) + 4)) = arg1;
    *((s32 *) (((u8 *) var_a3) + 8)) = arg2;
    *((f32 *) (((u8 *) var_a3) + 0x10)) = 1024.0f;
    *((s32 *) (((u8 *) var_a3) + 0x14)) = 0;
    new_var = ((u8 *) var_a3) + 0xC;
    *((f32 *) new_var) = 1024.0f;
    *((f32 *) (((u8 *) var_a3) + 0x18)) = fparg0;
    return var_t0;
}
