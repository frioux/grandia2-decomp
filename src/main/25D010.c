#include "common.h"

extern s32 njPaletteMode;
extern u32 *thTexListGetNum(s32);
extern s32 njCurrentTextureNum;
extern u32 njQuadColor;
extern u32 njQuadGbix;
extern char D_003FD050[];
extern void scePrintf(char *, s32);

void njSetPaletteMode(s32 value) {
    njPaletteMode = value;
}

void func_0025D020(void) {
}

void njSetPvmTextureList(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 var_a2;
    s32 var_a3;
    void *var_a1;
    var_a1 = arg1;
    var_a2 = arg2;
    var_a3 = arg3;
    *((void **) (((u8 *) arg0) + 0)) = var_a1;
    *((s32 *) (((u8 *) arg0) + 4)) = var_a3;
    if (var_a3 > 0) {
        do {
            *((s32 *) (((u8 *) var_a1) + 0)) = var_a2;
            var_a3 -= 1;
            *((s32 *) (((u8 *) var_a1) + 4)) = 0;
            var_a2 += 0x1C;
            *((s32 *) (((u8 *) var_a1) + 8)) = 0;
            var_a1 += 0xC;
        }
        while (var_a3 != 0);
    }
}

void njSetQuadTexture(s32 tex, u32 color) {
    u32 *p = thTexListGetNum(tex);
    s32 first;

    njCurrentTextureNum = tex;
    if (p == 0) {
        scePrintf(D_003FD050, tex);
        for (;;) {
        }
    }
    first = *p;
    njQuadColor = ((color >> 1) & 0xFF000000) | (color & 0xFFFFFF);
    njQuadGbix = first;
}
