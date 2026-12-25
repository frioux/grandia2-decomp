#include "common.h"

extern void func_001E1C48(s32);
extern void *D_00238EF8;

void func_001E2060(void) {
    int new_var;
    s32 var_s0;
    s32 var_s1;
    new_var = 0;
    var_s0 = new_var;
    if ((*((s32 *) (((u8 *) D_00238EF8) + new_var))) > new_var) {
        var_s1 = new_var;
        do {
            var_s0 += 1;
            func_001E1C48((*((s32 *) (((u8 *) D_00238EF8) + 4))) + var_s1);
            var_s1 += 0x70;
        }
        while (var_s0 < (*((s32 *) (((u8 *) D_00238EF8) + new_var))));
    }
}
