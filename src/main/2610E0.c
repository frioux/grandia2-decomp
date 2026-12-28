#include "common.h"

extern void func_0027C278(s32);
extern void func_00260408();
extern void func_002604D8();
extern void func_00260530(s32, s32);
extern void func_00260808();

void func_002610E0(void) {
    func_0027C278(1);
}

void func_002610E8(s32 arg0, s32 arg1) {
    func_00260408();
    func_002604D8();
    func_00260530(arg0, arg1);
    func_00260808();
}

extern s32 D_002E718C;
extern s32 D_002E7190;

void func_00261130(u16 format) {
    switch (format & 0x3800) {
    case 0x0:
        D_002E718C = 11;
        break;
    case 0x800:
        D_002E718C = 10;
        break;
    case 0x1000:
        D_002E718C = 3;
        break;
    case 0x1800:
        D_002E718C = 5;
        break;
    case 0x2000:
        D_002E718C = 8;
        break;
    case 0x2800:
        D_002E718C = 6;
        break;
    case 0x3000:
        D_002E718C = 2;
        break;
    case 0x3800:
        D_002E718C = 4;
        break;
    }
    switch (format & 0x700) {
    case 0x0:
        D_002E7190 = 11;
        break;
    case 0x100:
        D_002E7190 = 10;
        break;
    case 0x200:
        D_002E7190 = 9;
        break;
    case 0x300:
        D_002E7190 = 7;
        break;
    case 0x400:
        D_002E7190 = 8;
        break;
    case 0x500:
        D_002E7190 = 6;
        break;
    case 0x600:
        D_002E7190 = 2;
        break;
    case 0x700:
        D_002E7190 = 4;
        break;
    }
}
