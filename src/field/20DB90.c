#include "common.h"

extern s32 func_002093F8(s32 *);
extern s32 func_00209718();
extern s32 *D_00239ED4;
extern s32 D_00239ED8;
extern s32 D_00248B58;
extern s32 func_00209678();
extern s32 func_0020DD10();

void func_0020DB90(void) {
    func_002093F8(&D_00239ED8);
    func_00209718();
    D_00248B58 = 0;
    *D_00239ED4 = 0;
}

void func_0020DBD0(void) {
    func_002093F8(&D_00239ED8);
    func_0020DD10();
    func_00209678();
    D_00248B58 = 0;
    *D_00239ED4 = 0;
}
