#include "common.h"
#include "slots.h"

extern s32 *D_0023B140;

void func_0021E7F8(void) {
    s32 *temp_a0;
    s32 *var_s0;
    s32 var_s1;
    var_s1 = 0x13;
    var_s0 = (s32 *) (((u8 *) D_0023B140) + 4);
    do {
        *((s32 *) (((u8 *) var_s0) + 0)) = 0;
        temp_a0 = (s32 *) (((u8 *) var_s0) + 0xC);
        *((s32 *) (((u8 *) var_s0) + 4)) = 0;
        var_s1 -= 1;
        *((s32 *) (((u8 *) var_s0) + 8)) = 0;
        (*((s32 (**)(s32 *)) njUnitMatrixSlot))(temp_a0);
        var_s0 += 19;
    }
    while (var_s1 >= 0);
    *D_0023B140 = 0x14;
}
