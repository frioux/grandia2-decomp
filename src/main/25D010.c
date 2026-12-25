#include "common.h"

extern s32 D_002E7198;

void func_0025D010(s32 value) {
    D_002E7198 = value;
}

void func_0025D020(void) {
}

void func_0025D028(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 var_a2;
    s32 var_a3;
    void *var_a1;
    var_a1 = arg1;
    var_a2 = arg2;
    var_a3 = arg3;
    *((void **) (((u8 *) arg0) + 0)) = var_a1;
    *((s32 *) (((u8 *) arg0) + 4)) = var_a3;
    if (var_a3 > 0) {
        do {
            *((s32 *) (((u8 *) var_a1) + 0)) = var_a2;
            var_a3 -= 1;
            *((s32 *) (((u8 *) var_a1) + 4)) = 0;
            var_a2 += 0x1C;
            *((s32 *) (((u8 *) var_a1) + 8)) = 0;
            var_a1 += 0xC;
        }
        while (var_a3 != 0);
    }
}
