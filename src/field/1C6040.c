#include "common.h"

extern void func_001A1E50();
extern void func_00208BF0();
extern s8 D_00237290;
extern s32 D_00238628;
extern s8 D_002397E8;
extern s32 D_00246C30;
extern s32 D_00246C20;
extern s32 D_00246C1C;
extern s32 D_00246C18;

void func_001C6040(void) {
    D_00246C30 = 0;
    D_002397E8 = 0;
    D_00237290 = 0;
    func_00208BF0(D_00246C20);
    func_00208BF0(D_00246C1C);
    func_00208BF0(D_00246C18);
    func_00208BF0(D_00238628);
    func_001A1E50(1);
}
