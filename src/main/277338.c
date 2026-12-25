#include "common.h"

extern s32 D_0040186C;
extern s32 D_0040188C;
extern s32 D_00401890;
extern f32 D_00401874;
extern f32 D_00401878;
extern s32 D_00401898;
extern f32 D_0040187C;
extern f32 D_00401880;
extern f32 D_00401884;
extern s32 D_00401888;
extern s32 D_00401834;
extern s32 D_00401824;
extern s32 D_00401870;
extern s32 D_00401838;
extern s32 D_00401894;
extern s32 D_00401A04;
extern s32 D_00401A08;
extern s32 D_00401A0C;
extern s32 D_00401A10;
extern s32 D_00401A14;
extern s32 D_00401A18;
extern s32 D_00401A1C;
extern s32 D_00401A20;
extern s32 D_00401A24;
extern s32 D_00401A28;
extern s32 D_00401A2C;
extern s32 D_00401A30;
extern char D_011406C0[];
extern char *strcpy(char *, const char *);
/* G: 8 */

void func_00277338(void) {
    D_0040186C = 1;
}

void func_00277348(s32 arg0, s32 arg1) {
    D_0040188C = arg0 >> 1;
    D_00401890 = arg1 >> 1;
}

void func_00277360(f32 fparg0, f32 fparg1) {
    D_00401874 = fparg0;
    D_00401878 = fparg1;
    D_00401898 = 1;
}

void func_00277378(f32 fparg0, f32 fparg1) {
    D_0040187C = fparg0;
    D_00401880 = fparg1;
    D_00401898 = 1;
}

void func_00277390(f32 fparg0) {
    D_00401884 = fparg0;
    D_00401898 = 1;
}

void func_002773A0(s32 arg0) {
    D_00401888 = arg0;
}

void func_002773A8(s32 arg0) {
    D_00401834 = arg0 + 1;
}

s32 func_002773B8(const char *name, s32 a, s32 b) {
    D_00401824 = a;
    D_00401870 = b;
    D_00401838 = 1;
    D_00401A2C = 0;
    D_00401A0C = 0;
    D_00401A10 = 0;
    D_00401A14 = 0;
    D_00401A18 = 0;
    D_00401894 = 0;
    D_00401898 = 0;
    D_00401A1C = 0;
    D_00401A20 = 0;
    D_00401A24 = 0;
    D_00401A28 = 0;
    D_00401A30 = 0;
    D_00401A08 = 0;
    D_00401A04 = 0;
    strcpy(D_011406C0, name);
    return 0;
}
