/* parked: the disc keeps the compare constants in v0 (a chain of == on D_002397EC whose result nothing reads) */
#include "common.h"

extern u16 D_002397EC;

s32 func_00188BF8(void) {
    switch (D_002397EC) {
    case 0xFFFF:
        return 0xFFFF;
    case 0x100:
        return 0x100;
    case 0x110:
        return 0x110;
    case 0x120:
    case 0x130:
        return 0x120;
    default:
        return 0x1000;
    }
}
