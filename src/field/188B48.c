#include "common.h"

extern u16 D_002397EC;
extern void func_00186738(void);
extern void DebugItemInput(void);
extern void func_00187920(void);

void func_00188B48(void) {
    switch (D_002397EC) {
    case 0xFFFF:
        func_00186738();
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        DebugItemInput();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        func_00187920();
        break;
    }
}

extern u16 D_002397EC;

s32 func_00188BF8(void) {
    s32 last = 0x130;
    u16 key = D_002397EC;

    if (key != 0xFFFF && key != 0x100 && key != 0x110 && key != 0x120 && key != last) {
        return 0x1000;
    }
}
