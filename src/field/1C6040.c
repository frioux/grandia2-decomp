#include "common.h"

extern void MenuFreeTextures();
extern void FieldHeapFree();
extern s8 D_00237290;
extern s32 D_00238628;
extern s8 D_002397E8;
extern s32 D_00246C30;
extern s32 D_00246C20;
extern s32 D_00246C1C;
extern s32 D_00246C18;

void AreaMapClose(void) {
    D_00246C30 = 0;
    D_002397E8 = 0;
    D_00237290 = 0;
    FieldHeapFree(D_00246C20);
    FieldHeapFree(D_00246C1C);
    FieldHeapFree(D_00246C18);
    FieldHeapFree(D_00238628);
    MenuFreeTextures(1);
}
