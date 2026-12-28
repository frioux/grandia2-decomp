#include "common.h"

extern s32 D_002E715C;
extern char D_003FC9D0[];
extern void scePrintf(const char *);
extern s32 njCurrentMatrix;
extern s32 njMatrixStackDepth;
extern s32 njPopMatrix(s32);

void func_0025ABD0(s32 value) {
    D_002E715C = value;
}

void njPolygonCullingSize(void) {
    scePrintf(D_003FC9D0);
}

s32 njPopMatrix(s32 arg0) {
    if (njMatrixStackDepth == arg0) {
        return 0;
    }
    njMatrixStackDepth -= arg0;
    njCurrentMatrix -= arg0 << 6;
    return 1;
}

s32 njPopMatrixEx(void) {
    return njPopMatrix(1);
}

extern s32 D_002E6AF4;
extern char D_0040B850[];
extern char D_003FC9E8[];
extern s32 strlen(const char *);
extern s32 toupper(s32);

void func_0025AC50(s32 pos, const char *str) {
    s32 i;
    s32 len = strlen(str);

    D_0040B850[D_002E6AF4++] = pos >> 16;
    D_0040B850[D_002E6AF4++] = pos - 1;
    for (i = 0; i < len + 1; i++) {
        D_0040B850[D_002E6AF4++] = toupper(*str++);
    }
    if (D_002E6AF4 >= 0x800) {
        scePrintf(D_003FC9E8);
    }
}
