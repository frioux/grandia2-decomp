#include "common.h"

u32 thTexPixelBytes(u32 arg0, s32 arg1) {
    switch (arg1) {
    case 3:
        return arg0 * 4;
    case 1:
    case 2:
        return arg0 * 2;
    case 4:
        return arg0;
    case 5:
        return arg0 >> 1;
    default:
        return arg0 * 2;
    }
}

s32 thTexTypeToPsm(s32 arg0) {
    switch (arg0) {
    case 3:
        return 0;
    case 1:
    case 2:
        return 2;
    case 4:
        return 0x13;
    case 5:
        return 0x14;
    default:
        return 2;
    }
}
