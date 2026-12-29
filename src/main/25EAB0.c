#include "common.h"

extern u8 pdPeripherals[];
extern u8 D_0040D61C[];
extern u8 D_0040D650[];
extern u8 D_0040D684[];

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
            return D_0040D61C;
        case 12:
            return D_0040D650;
        case 18:
            return D_0040D684;
    }
}
