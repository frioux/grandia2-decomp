#include "common.h"

extern char D_003FC278[];
extern void scePrintf(char *);
extern char D_003FC290[];
extern s32 njControl3DFlags;
extern s32 njControl3DToggleBits;
extern f32 cosf(f32);

void njColorClampMode(void) {
    scePrintf(D_003FC278);
}

void njCombination(void) {
    scePrintf(D_003FC290);
}

void njControl3D(s32 arg0) {
    if (arg0 & 0x40000000) {
        njControl3DToggleBits ^= arg0 & 0x3FF00000;
        return;
    }
    njControl3DFlags = arg0;
}

f32 njCos(s32 x) {
    return cosf(x * 6.283184 / 65536.0);
}
