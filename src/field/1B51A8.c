#include "common.h"

extern u32 D_00237388;

void func_001B51A8(s32 lit) {
    u8 color[4];
    u32 mode;

    mode = D_00237388;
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
        (*(s32 (**)(s32, u8 *))0x101680)(1, color);
        break;
    case 1:
        (*(s32 (**)(s32, u8 *))0x101680)(2, color);
        break;
    case 2:
        (*(s32 (**)(s32, u8 *))0x101680)(7, color);
        break;
    case 3:
        (*(s32 (**)(s32, u8 *))0x101680)(8, color);
        break;
    case 4:
        (*(s32 (**)(s32, u8 *))0x101680)(13, color);
        break;
    case 5:
        (*(s32 (**)(s32, u8 *))0x101680)(14, color);
        break;
    case 6:
        (*(s32 (**)(s32, u8 *))0x101680)(19, color);
        break;
    case 7:
        (*(s32 (**)(s32, u8 *))0x101680)(20, color);
        break;
    }
}
