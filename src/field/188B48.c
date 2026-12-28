#include "common.h"

extern u16 gMenuPage;
extern void func_00186738(void);
extern void func_00186F10(void);
extern void func_00187920(void);

void func_00188B48(void) {
    switch (gMenuPage) {
    case 0xFFFF:
        func_00186738();
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        func_00186F10();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        func_00187920();
        break;
    }
}

extern u16 gMenuPage;

s32 func_00188BF8(void) {
    s32 last = 0x130;
    u16 key = gMenuPage;

    if (key != 0xFFFF && key != 0x100 && key != 0x110 && key != 0x120 && key != last) {
        return 0x1000;
    }
}
