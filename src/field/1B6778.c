#include "common.h"

extern void func_001AD340(void);
extern void func_001AD598(void);
extern void func_001AE5A0(void);
extern void func_001AF778(void);
extern void func_001B0750(void);
extern void func_001B1760(void);
extern void func_001B17A8(void);
extern void func_001B3528(void);
extern void func_001B4948(void);
extern void func_001B4A48(void);
extern void func_001B5D18(void);
extern volatile s32 D_002378C0;
extern u16 D_002397EC;

/* draws one frame of the menu screen numbered in D_002397EC */
void func_001B6778(void) {
    D_002378C0++;
    switch (D_002397EC) {
    case 0xFFFF:
        func_001AD340();
        break;
    case 0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        func_001AD598();
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        func_001AE5A0();
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        func_001AF778();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        func_001B0750();
        break;
    case 0x4000:
        func_001B1760();
        /* fall through */
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        func_001B17A8();
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        func_001B3528();
        break;
    case 0x6000:
        func_001B4948();
        break;
    case 0x7000:
        func_001B4A48();
        break;
    case 0xE000:
    case 0xE001:
    case 0xE002:
    case 0xE003:
    case 0xE010:
    case 0xE011:
    case 0xE020:
        func_001B5D18();
        break;
    case 0xE800:
    case 0xE810:
        func_001B5D18();
        break;
    }
}
