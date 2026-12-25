#include "common.h"

extern void func_00269700(void);
extern void func_00272130(void);
extern f32 D_002E7180;
extern s32 D_002E7158;
extern s32 D_002E715C;
extern s32 D_002E7160;
extern s32 D_002E7168;
extern s32 D_002E7178;
extern s32 D_002E7184;
extern s32 D_002E7188;

void func_0026A730(void) {
    func_00269700();
    D_002E7158 = 0;
    D_002E715C = 0;
    D_002E7160 = 0;
    D_002E7168 = 0;
    D_002E7178 = 0;
    D_002E7180 = 1.0f;
    D_002E7184 = 0;
    D_002E7188 = 0;
    func_00272130();
}
