#include "common.h"

extern u32 *D_00820BA8;
extern u32 D_00820B98;

void func_00260408(void) {
    *D_00820BA8++ = 0x13000000;
}

void func_00260428(void) {
    while ((u32)D_00820BA8 & 0xF) {
        *D_00820BA8++ = 0;
    }
}

void func_00260468(u32 value) {
    *D_00820BA8++ = D_00820B98 | 0x60018000;
    *D_00820BA8++ = value;
    D_00820B98++;
}
