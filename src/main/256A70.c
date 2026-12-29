#include "common.h"

extern void movUpdateColors(void);
extern f32 movBrightness;
extern f32 movDarknessScale;

void func_00256A70(void) {
}

void func_00256A78(void) {
}

void func_00256A80(void) {
}

void func_00256A88(void) {
}

void movSetBrightness(s32 unused, s32 value) {
    movBrightness = value / 255.0f;
    movUpdateColors();
}

void movSetDarkness(s32 unused, s32 value) {
    movDarknessScale = (255 - value) / 255.0f;
    movUpdateColors();
}
