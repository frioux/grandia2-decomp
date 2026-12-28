#include "common.h"

extern void func_00263FF8();
extern void func_00265658();
extern void func_002656E0();
extern void func_00265870();
extern void func_002658A0(s32 *, s32);
extern void func_002658E8(s32 *, s32, s32 *, s32);
extern void func_00265B30(s32 *, s32);
extern void func_00269B50();
extern void func_0026A358();
extern void func_0026A400();
extern void func_00270B40();
extern void func_00272118();
extern s32 njFadeEnabled;
extern s32 D_002E750C;
extern s32 (*D_002E7514)();
extern s32 D_002E7728;
extern s32 D_844E90;
extern s32 D_844F58;
extern s32 D_8458B8;
extern s32 D_BB47B8;
extern s32 D_00845980;
extern s32 D_00845984;
extern s32 D_00BB5758;
extern s32 D_00845988;

void func_0026A638(void) {
    s32 temp_a1;
    func_00263FF8();
    func_00265658();
    temp_a1 = D_00845980;
    if (temp_a1 != 0) {
        func_002658A0(&D_844E90, temp_a1);
    }
    func_002656E0();
    func_00265870();
    func_00265B30(&D_844F58, D_00845984);
    func_002658E8(&D_BB47B8, D_00BB5758, &D_844F58, D_00845984);
    func_002658A0(&D_8458B8, D_00845988);
    if (njFadeEnabled != 0) {
        func_0026A400();
    }
    D_002E750C = 1;
    D_002E7728 = 0;
    func_00270B40();
    func_00272118();
    if (D_002E7514 != 0) {
        D_002E7514();
    }
    func_0026A358();
    func_00269B50();
}
