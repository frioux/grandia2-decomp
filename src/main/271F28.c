#include "common.h"

extern s32 D_003E98F0;
extern s32 D_DBBEA0;

void func_00271F28(void) {
    s32 *var_v1_2;
    s32 *var_v0;
    u8 *new_var;
    s32 var_v1;
    var_v1 = 0x3F;
    new_var = (u8 *) (&D_003E98F0);
    var_v0 = (s32 *) (new_var + 0xFC);
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 -= 1;
    }
    while (var_v1 >= 0);
    var_v1_2 = &D_DBBEA0;
    do {
        *((u32 *) (((u8 *) var_v1_2) + 0)) = 0xFFFFFFFF;
        *((s32 *) (((u8 *) var_v1_2) + 4)) = 0;
        *((s32 *) (((u8 *) var_v1_2) + 8)) = 0;
        var_v1_2 += 3;
    }
    while (((s32) var_v1_2) < ((s32) ((s32 *) (((u8 *) (&D_DBBEA0)) + 0xFB4))));
}
