#include "common.h"

extern s32 func_00256440(void);
extern void func_002772A8(void);
extern s32 func_00256458(void);
extern u32 D_002E70D4;
extern s32 movVblank(s32);
extern s32 D_002E6AF0;
extern void func_00277318(s32 *, s32 *);
extern void func_002559C0(s32, s32, s32);

void func_00256778(void) {
}

void func_00256780(void) {
    s32 a, b;

    if (func_00256440() != 0) {
        func_002772A8();
    }
    if (func_00256458() != 0) {
        D_002E6AF0 = movVblank(D_002E70D4 & 1);
    } else {
        D_002E6AF0 = 0;
    }
    if (func_00256440() != 0 && D_002E6AF0 != 0) {
        func_00277318(&a, &b);
        func_002559C0(D_002E6AF0, a, b);
    }
}

extern s32 D_0040B820;
extern f32 D_00401884;
extern s32 movCurrentMovie;
extern void (*D_0040A724)(s32, s32, s32, s32);
extern s32 D_0040A728;
extern s32 D_0040A730;
extern void __th_PolygonEntry(s32, s32, f32 *, s32, u64);
extern void func_00277430(s32 *, s32 *);
extern s32 func_00277448(void);

/* draw the background polygon, tell the callback of a new size, follow the state */
void func_00256810(void) {
    s32 width;
    s32 height;
    s32 next;
    s32 two = 2; /* a variable: the disc keeps it in a saved register */

    __th_PolygonEntry(0, 0xD, &D_00401884, 0, D_0040B820 ? two : 0);
    if ((u32)(movCurrentMovie - 1) < 2) {
        if (D_0040A724 != 0 && movCurrentMovie == two) {
            func_00277430(&width, &height);
            if (D_0040A730 != width) {
                D_0040A730 = width;
                D_0040A724(D_0040A728, width, width * height, height);
            }
        }
        next = func_00277448();
        if (next == 0) {
            movCurrentMovie = 3;
        } else if (next == 2) {
            movCurrentMovie = 1;
        } else {
            movCurrentMovie = 2;
        }
    }
}
