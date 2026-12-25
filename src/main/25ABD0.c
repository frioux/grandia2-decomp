#include "common.h"

extern s32 D_002E715C;
extern char D_003FC9D0[];
extern void func_002A6A80(const char *);
extern s32 D_002E6BA0;
extern s32 D_002E6CD0;
extern s32 func_0025ABF0(s32);

void func_0025ABD0(s32 value) {
    D_002E715C = value;
}

void njPolygonCullingSize(void) {
    func_002A6A80(D_003FC9D0);
}

s32 func_0025ABF0(s32 arg0) {
    if (D_002E6CD0 == arg0) {
        return 0;
    }
    D_002E6CD0 -= arg0;
    D_002E6BA0 -= arg0 << 6;
    return 1;
}

s32 func_0025AC30(void) {
    return func_0025ABF0(1);
}

extern s32 D_002E6AF4;
extern char D_0040B850[];
extern char D_003FC9E8[];
extern s32 func_0029C6E4(const char *);
extern s32 func_0029DF80(s32);

void func_0025AC50(s32 pos, const char *str) {
    s32 i;
    s32 len = func_0029C6E4(str);

    D_0040B850[D_002E6AF4++] = pos >> 16;
    D_0040B850[D_002E6AF4++] = pos - 1;
    for (i = 0; i < len + 1; i++) {
        D_0040B850[D_002E6AF4++] = func_0029DF80(*str++);
    }
    if (D_002E6AF4 >= 0x800) {
        func_002A6A80(D_003FC9E8);
    }
}
