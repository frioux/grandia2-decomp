#include "common.h"

extern void func_00277CB8();
extern void func_002789B0();
extern void func_00278EE0(s32 *);
extern s32 D_003F36E0;
extern void func_002790E0(s32 *);
extern void func_00279218(s32 *);
extern void func_00274E10();

s32 func_00278758(void) {
    return 0x1;
}

s32 func_00278760(void) {
    func_002789B0();
    func_00277CB8();
    func_00278EE0(&D_003F36E0);
    return 1;
}

s32 func_00278798(void) {
    func_002790E0(&D_003F36E0);
    return 1;
}

s32 func_002787C0(void) {
    func_00279218(&D_003F36E0);
    return 1;
}

s32 func_002787E8(void) {
    s32 var_v0;

    func_00274E10();
    var_v0 = 0x18F;
    do {
        var_v0 -= 1;
    } while (var_v0 >= 0);
    return 1;
}
