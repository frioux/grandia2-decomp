#include "common.h"

extern void func_00277CB8();
extern void func_002789B0();
extern void viBufAddDMA(s32 *);
extern s32 D_003F36E0;
extern void viBufStopDMA(s32 *);
extern void viBufRestartDMA(s32 *);
extern void iopUpdate();

s32 func_00278758(void) {
    return 0x1;
}

s32 func_00278760(void) {
    func_002789B0();
    func_00277CB8();
    viBufAddDMA(&D_003F36E0);
    return 1;
}

s32 func_00278798(void) {
    viBufStopDMA(&D_003F36E0);
    return 1;
}

s32 func_002787C0(void) {
    viBufRestartDMA(&D_003F36E0);
    return 1;
}

s32 func_002787E8(void) {
    s32 var_v0;

    iopUpdate();
    var_v0 = 0x18F;
    do {
        var_v0 -= 1;
    } while (var_v0 >= 0);
    return 1;
}
