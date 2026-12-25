#include "common.h"

extern void func_002510C0(s32, s32);
extern s32 D_002AF4BC;
extern s32 D_002AF4C0;
extern u32 D_002E4F38;
extern u32 D_002E4F24;
extern s32 D_002E4F28;
extern s32 D_002E4F2C;
extern s32 D_002E4F30;
extern s32 D_002E4F34;

void func_00251060(void) {
    s32 var_v0;
    D_002AF4BC = 0;
    D_002AF4C0 = 0;
    D_002E4F38 = 0xFFFFFFFF;
    func_002510C0(0xF, 6);
    var_v0 = 7;
    do {
        var_v0 -= 1;
    }
    while (var_v0 >= 0);
}

void func_002510C0(s32 arg0, s32 arg1) {
    D_002E4F24 = 0xFFFFFFFF;
    D_002E4F28 = arg0;
    D_002E4F2C = arg1;
    D_002E4F30 = arg0;
    D_002E4F34 = 0;
}
