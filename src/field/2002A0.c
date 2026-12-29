#include "common.h"

extern void func_00200348(s32, s32, s32, s32);
extern void MdlPoolSelect(s32 *);
extern s32 D_00239500;
extern s32 D_00239508;
extern s32 D_00239524;
extern s32 D_0023958C;
extern s32 D_00239594;
extern s32 gFldModelPool;
extern s32 D_0023A1A8;

void func_002002A0(s32 arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s1_2;
    if (arg0 <= 0) {
        return;
    }
    temp_s1 = D_00239500;
    D_00239524 = arg0;
    if (temp_s1 != 0) {
        temp_s0 = D_0023958C;
        MdlPoolSelect(&D_0023A1A8);
        func_00200348(arg0, temp_s1, temp_s0, 1);
    }
    temp_s1_2 = (temp_s1 = D_00239508);
    if (temp_s1_2 != 0) {
        temp_s0_2 = D_00239594;
        MdlPoolSelect(&gFldModelPool);
        func_00200348(arg0, temp_s1_2, temp_s0_2, 0);
    }
}
