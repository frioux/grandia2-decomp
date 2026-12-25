#include "common.h"

extern void func_00269508(s32 *);
extern s32 D_00B891EC;
extern s32 D_00BB47B0;
extern s32 D_00BB5758;
extern s32 D_00BB5C10;
extern s32 D_B891F0;
extern void func_002694E8(s32 *);
extern s32 D_00BB8AF8;
extern s32 D_BB5C18;
extern void func_00269518(s32 *);
extern s32 D_002E7114;
extern s32 D_00B891A8;
extern s32 D_00B891AC;
extern s32 D_00B891B0;
extern s32 D_B72408;
extern s32 D_B891B8;

void func_002695D8(void) {
    s32 *var_s1;
    s32 var_s0;

    var_s1 = &D_B891F0;
    D_00B891EC = 0;
    var_s0 = 0x63F;
    D_00BB47B0 = 0;
    D_00BB5758 = 0;
    D_00BB5C10 = 0;
    do {
        var_s0 -= 1;
        func_00269508(var_s1);
        var_s1 += 27;
    } while (var_s0 >= 0);
}

void func_00269640(void) {
    s32 *var_s1;
    s32 var_s0;

    var_s1 = &D_BB5C18;
    var_s0 = 0x1F3;
    D_00BB8AF8 = 0;
    do {
        var_s0 -= 1;
        func_002694E8(var_s1);
        var_s1 += 6;
    } while (var_s0 >= 0);
}

void func_00269690(void) {
    s32 *var_s1;
    s32 var_s0;

    D_00B891A8 = 0;
    var_s1 = &D_B72408;
    var_s0 = 0x707;
    D_00B891AC = 0;
    D_00B891B0 = 0;
    do {
        var_s0 -= 1;
        func_00269518(var_s1);
        var_s1 += 13;
    } while (var_s0 >= 0);
    D_002E7114 = 0;
    func_00269518(&D_B891B8);
}
