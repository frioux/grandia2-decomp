#include "common.h"

extern s32 btlEnemyUnits;

f32 AiMeanParamChange(s32 arg0) {
    f32 var_f1;
    s32 *var_v1;
    s32 var_a1;
    s32 var_a2;
    var_f1 = 0.0f;
    var_v1 = &btlEnemyUnits;
    var_a2 = 0;
    var_a1 = 0xB;
    do {
        if ((*((s32 *) (((u8 *) var_v1) + 0x48))) >= 0x40) {
            var_a2 += 1;
            if (arg0 & 1) {
                var_f1 += (f32) (*((s32 *) (((u8 *) var_v1) + 0x208)));
            }
            if (arg0 & 2) {
                var_f1 += (f32) (*((s32 *) (((u8 *) var_v1) + 0x20C)));
            }
            if (arg0 & 4) {
                var_f1 += (f32) (*((s32 *) (((u8 *) var_v1) + 0x210)));
            }
            var_a1 -= 1;
            if (arg0 & 8) {
                var_f1 += (f32) (*((s32 *) (((u8 *) var_v1) + 0x214)));
            }
        } else {
            var_a1 -= 1;
        }
        var_v1 += 149;
    }
    while (var_a1 >= 0);
    if (var_a2 == 0) {
        return 0.0f;
    }
    return var_f1 / ((f32) var_a2);
}
