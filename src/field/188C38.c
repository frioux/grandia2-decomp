#include "common.h"

extern u16 D_002397EC;
extern void func_00186C88(void);
extern void func_001870B0(void);
extern void func_001884D0(void);

void func_00188C38(void) {
    switch (D_002397EC) {
    case 0xFFFF:
        func_00186C88();
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        func_001870B0();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        func_001884D0();
        break;
    }
}
