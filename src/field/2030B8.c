#include "common.h"

extern void func_001D3DE0(s32);
extern s32 func_001D51C8(s32);
extern void func_00202C58(s32, s32);
extern void func_002093F8(s32 *);
extern s32 D_0023A1A8;

void func_002030B8(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;

    var_s1 = arg0;
    func_001D3DE0(arg1);
    var_s0 = 0;
    func_002093F8(&D_0023A1A8);
    if (arg1 > 0) {
        do {
            temp_v0 = func_001D51C8(var_s0);
            var_s0 += 1;
            func_00202C58(temp_v0, var_s1);
            var_s1 += 0x78;
        } while (var_s0 < arg1);
    }
}
