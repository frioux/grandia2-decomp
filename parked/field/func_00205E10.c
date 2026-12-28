/* score 21 - same size, a few registers or instructions in another order */
#include "common.h"

typedef struct {
    u8 *data;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} S205E10Window;

extern u8 D_002397D8[];
extern s32 D_002386FC;
extern s32 D_002372A8;
extern s32 D_00238718;
extern s32 D_00238700;
extern s32 D_00238704;
extern s32 D_00238710;
extern s32 D_002386C0[];
extern void func_002049D0(s32);
extern void func_0019FA00();

void func_00205E10(s32 kind) {
    S205E10Window window;

    window.data = D_002397D8;
    window.unkC = 0x18;
    window.unk18 = 0x200;
    window.unk4 = 0;
    window.unk8 = 0x200;
    window.unk10 = 0;
    window.unk14 = 0;
    switch (kind) {
    case 0:
        func_002049D0(D_002386FC);
        break;
    case 1:
        if (D_002372A8 != 0) {
            func_002049D0(D_00238718);
        } else {
            func_002049D0(D_00238700);
        }
        break;
    case 2:
        func_002049D0(D_00238704);
        break;
    case 3:
        func_002049D0(D_00238710);
        break;
    case 4:
        func_002049D0(D_002386C0[27]);
        func_0019FA00(D_002386C0[24], D_002397D8, 0, 0x200);
        break;
    case 5:
        func_002049D0(D_002386C0[27]);
        func_0019FA00(D_002386C0[25], D_002397D8, 0, 0x200);
        break;
    case 6:
        func_002049D0(D_002386C0[27]);
        func_0019FA00(D_002386C0[26], D_002397D8, 0, 0x200);
        break;
    }
}
