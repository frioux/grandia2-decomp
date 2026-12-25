#include "common.h"

extern void func_00208BF0(s32);
extern s32 D_00236E6C;
extern s32 D_00236E70;
extern s32 D_00236E74;
extern s32 D_00236E78;

void func_0019E918(s32 arg0) {
    if (arg0 != 0) {
        func_00208BF0(D_00236E6C);
        func_00208BF0(D_00236E70);
        func_00208BF0(D_00236E74);
    }
    func_00208BF0(D_00236E78);
}
