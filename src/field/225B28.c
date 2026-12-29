#include "common.h"

extern void func_002081C8(s32);
extern s32 func_002081E8(s32);
extern s32 func_00208210(s32);
extern s32 func_00208238(s32);
extern s32 func_00208260(s32, s32, s32 *);
extern void func_00208BF0(s32);
extern void func_00225C00(s32);
extern s32 D_0023B2B0;
extern s32 func_00208B40;
extern u32 D_00249780;

s32 func_00225B28(void) {
    s32 temp_v0;
    switch (D_0023B2B0) {
        case 0:
  do { D_00249780 = func_00208260(0x81, 7, &func_00208B40); D_0023B2B0 += 1; } while (0); /* matching quirk */
            return 0;
        case 1:
            if (func_002081E8(D_00249780) == 2) {
            if (func_00208238(D_00249780) != 0) {
                temp_v0 = func_00208210(D_00249780);
                func_00225C00(temp_v0);
                func_00208BF0(temp_v0);
            }
            D_0023B2B0 = 0;
            func_002081C8(D_00249780);
            return 1;
        }
            return 0;
        default:
            return 0;
    }
}
