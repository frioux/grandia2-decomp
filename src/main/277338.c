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
