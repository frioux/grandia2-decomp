#include "common.h"

extern void *D_00246BC0;

void func_001C3980(void) {
    s32 var_a1;
    void *var_v1;
    var_a1 = 3;
    var_v1 = D_00246BC0;
    do {
        var_a1 -= 1;
        if ((*((s8 *) (((u8 *) var_v1) + 2))) != 0) {
            *((s8 *) (((u8 *) var_v1) + 2)) = (s8) (((u8) (*((s8 *) (((u8 *) var_v1) + 2)))) - 1);
            *((f32 *) (((u8 *) var_v1) + 8)) = (f32) ((*((f32 *) (((u8 *) var_v1) + 8))) + (*((f32 *) (((u8 *) var_v1) + 0x10))));
            *((f32 *) (((u8 *) var_v1) + 0xC)) = (f32) ((*((f32 *) (((u8 *) var_v1) + 0xC))) + (*((f32 *) (((u8 *) var_v1) + 0x14))));
        }
        var_v1 += 0x18;
    }
    while (var_a1 >= 0);
}
