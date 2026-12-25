#include "common.h"

extern void func_00205BD0(s32, s32);

void func_00206148(s32 which) {
    switch (which) {
    case 1:
        func_00205BD0(0x6000, 0);
        break;
    case 2:
        func_00205BD0(0x7000, 0);
        break;
    case 3:
        func_00205BD0(0x9000, 0);
        break;
    case 4:
        func_00205BD0(0xA000, 0);
        break;
    case 5:
        func_00205BD0(0xB000, 0);
        break;
    }
}
