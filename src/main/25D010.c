#include "common.h"

extern s32 D_002E7198;
extern u32 *func_002745D8(s32);
extern s32 D_002E6D28;
extern u32 D_002E7500;
extern u32 D_002E74FC;
extern char D_003FD050[];
extern void func_002A6A80(char *, s32);

void func_0025D010(s32 value) {
    D_002E7198 = value;
}

void func_0025D020(void) {
}

void func_0025D028(void *arg0, void *arg1, s32 arg2, s32 arg3) {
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
    u32 *p = func_002745D8(tex);
    s32 temp_new;
    D_002E6D28 = tex;
    if (p == 0) {
        func_002A6A80(D_003FD050, tex);
        for (;;) {
        }
    }
    temp_new = *p;
    D_002E7500 = ((color >> 1) & 0xFF000000) | (color & 0xFFFFFF);
    D_002E74FC = temp_new;
}
