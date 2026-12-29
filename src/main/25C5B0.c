#include "common.h"

extern void gsSetClearColor(s32, s32, s32, s32);

void njSetBackColor(u32 color) {
    gsSetClearColor((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF, color >> 24);
}
