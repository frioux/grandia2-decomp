#include "common.h"
#include "slots.h"

extern u32 gSaveCardPort;

void MenuCardBeepSet(s32 lit) {
    u8 color[4];
    u32 mode;

    mode = gSaveCardPort;
    if (lit == 0) {
        color[0] = 0;
        color[1] = 0;
    } else {
        color[0] = 0xD0;
        color[1] = 0x80;
    }
    color[2] = 0;
    color[3] = 0;
    switch (mode) {
    case 0:
        func_0025ECF8(1, color);
        break;
    case 1:
        func_0025ECF8(2, color);
        break;
    case 2:
        func_0025ECF8(7, color);
        break;
    case 3:
        func_0025ECF8(8, color);
        break;
    case 4:
        func_0025ECF8(13, color);
        break;
    case 5:
        func_0025ECF8(14, color);
        break;
    case 6:
        func_0025ECF8(19, color);
        break;
    case 7:
        func_0025ECF8(20, color);
        break;
    }
}
