#include "common.h"

extern void func_00208BF0(s32);
extern s32 D_0023B184;
extern s32 D_0023B188;
extern s32 D_0023B18C;
extern s32 D_0023B190;
extern s32 D_0023B198;
extern s32 D_0023B19C;
extern s32 D_0023B1A0;
extern s32 D_0023B1C8;

void func_00223798(void) {
    if (D_0023B1A0 > 0) {
        func_00208BF0(D_0023B18C);
        func_00208BF0(D_0023B188);
        func_00208BF0(D_0023B184);
        D_0023B18C = 0;
        D_0023B188 = 0;
        D_0023B184 = 0;
        D_0023B190 = 0;
        D_0023B1A0 = 0;
        D_0023B1C8 = 0;
        D_0023B198 = 0;
        D_0023B19C = 0;
    }
}
