#include "common.h"

extern void func_001A1E50(s32);
extern void MenuSetupStatusLabels();
extern void func_001A2980(s32);
extern void func_001A3E50(s32);
extern void func_001C72D0(s32);
extern void FieldHeapFree();
extern s8 gFieldShopOpen;
extern s32 D_00239830;
extern s32 D_00246C10[];

void func_001C1738(void) {
    func_001C72D0(1);
    func_001A2980(0);
    func_001A3E50(0);
    func_001A1E50(1);
    MenuSetupStatusLabels();
    D_00239830 = -1;
    gFieldShopOpen = 0;
    FieldHeapFree(D_00246C10[0]);
}
