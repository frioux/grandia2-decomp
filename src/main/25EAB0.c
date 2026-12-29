#include "common.h"

extern u8 pdPeripherals[];
extern u8 pdPeripheralPort1[];
extern u8 pdPeripheralPort2[];
extern u8 pdPeripheralNone[];

void func_0025EAB0(void) {
}

void pdExitPeripheral(void) {
}

void func_0025EAC0(void) {
}

void func_0025EAC8(void) {
}

u8 *pdGetPeripheral(u32 i) {
    switch (i) {
        case 0:
            return pdPeripherals;
        case 6:
            return pdPeripheralPort1;
        case 12:
            return pdPeripheralPort2;
        case 18:
            return pdPeripheralNone;
    }
}
