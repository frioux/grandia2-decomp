#include "common.h"

extern s32 func_002AB880(s32 *, s32 *, s32);
extern s32 D_003FA724;
extern s32 *D_003FA758;
extern s32 D_114CB28;
extern void func_0029AEA0(s32 *, s32, s32);
extern s32 D_003FA754;

s32 func_002A91E0(void) {
    s32 var_s0;

    var_s0 = 0;
    if (func_002AB880(&D_114CB28, &D_003FA724, 4) != 0) {
        var_s0 = func_002AB880(&D_114CB28, D_003FA758, 4) != 0;
    }
    return var_s0;
}

s32 func_002A9248(void) {
    D_003FA754 = -1;
    func_0029AEA0(&D_114CB28, 0, 4);
    return 0;
}
