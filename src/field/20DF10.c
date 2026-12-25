#include "common.h"

extern void func_00216EC0(s32);
extern s32 *D_00239ED4;

void func_0020DF10(void) {
    s32 temp_v1;
    s32 var_s0;
    var_s0 = 0;
    if ((*D_00239ED4) > 0) {
        do {
            temp_v1 = var_s0 * 4;
            var_s0 += 1;
            func_00216EC0(*((s32 *) (((u8 *) ((s32 *) (((u8 *) D_00239ED4) + temp_v1))) + 4)));
        }
        while (var_s0 < (*D_00239ED4));
    }
}
