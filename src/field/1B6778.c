#include "common.h"
#include "field_draw.h"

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
extern void func_001AD2E0(void);
extern void func_001AD3F0(void);
extern void func_001AE230(void);
extern void func_001AF0A8(void);
extern void func_001B0548(void);
extern void func_001B1288(void);
extern void func_001B2CB8(void);
extern void func_001B40B0(void);
extern void func_001B49E8(void);
extern void func_001B52A0(void);
extern void func_001BDD68(void);
extern void func_001B8BA0(void);
extern void func_001B8B40(void);
extern void func_001B8D10(s32 arg);
extern void func_001BF728(MovingWindow *window, s32 arg);
extern MovingWindow *D_0023848C;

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

/* runs one frame of the menu screen numbered in D_002397EC: the windows, the screen, then what it shares with others */
void func_001B6A58(void) {
    MovingWindow *window;
    s32 i;

    if ((D_002397EC & 0xF000) != 0xE000) {
        window = D_0023848C;
        for (i = 0; i < 8; i++, window++) {
            func_001BF728(window, 0);
        }
    }
    switch (D_002397EC) {
    case 0xFFFF:
        func_001AD2E0();
        break;
    case 0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        func_001AD3F0();
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        func_001AE230();
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        func_001AF0A8();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        func_001B0548();
        break;
    case 0x4000:
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        func_001B1288();
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        func_001B2CB8();
        break;
    case 0x6000:
    case 0x6100:
    case 0x6110:
    case 0x6200:
        func_001B40B0();
        break;
    case 0x7000:
        func_001B49E8();
        break;
    case 0xE000:
    case 0xE001:
    case 0xE002:
    case 0xE003:
    case 0xE010:
    case 0xE011:
    case 0xE020:
        func_001B52A0();
        break;
    case 0xE800:
    case 0xE810:
        break;
    }
    if (D_002397EC == 0xFFFF || D_002397EC == 0x100 || D_002397EC == 0x110 || D_002397EC == 0x120 || D_002397EC == 0x130 || D_002397EC == 0x1000 || D_002397EC == 0x1110 || D_002397EC == 0x1120 || D_002397EC == 0x2000 || D_002397EC == 0x3000 || D_002397EC == 0x5000) {
        func_001BDD68();
    }
    if (D_002397EC == 0x130 || D_002397EC == 0x1100 || D_002397EC == 0x4010 || D_002397EC == 0x4110 || D_002397EC == 0x4210) {
        func_001B8D10(1);
    } else if (D_002397EC == 0xFFFF || D_002397EC == 0x1000 || D_002397EC == 0x2000 || D_002397EC == 0x4000 || D_002397EC == 0x4100 || D_002397EC == 0x4200 || D_002397EC == 0x5000) {
        func_001B8D10(0);
    }
    if (!(D_002397EC == 0x3000 || D_002397EC == 0x3100 || D_002397EC == 0 || D_002397EC == 0x1100 || D_002397EC == 0x2100 || D_002397EC == 0x2200 || D_002397EC == 0x4010 || D_002397EC == 0x4110 || D_002397EC == 0x4210 || D_002397EC == 0x5100 || D_002397EC == 0x5200 || D_002397EC == 0xE000 || D_002397EC == 0xE001 || D_002397EC == 0xE002 || D_002397EC == 0xE003 || D_002397EC == 0xE010 || D_002397EC == 0xE011 || D_002397EC == 0xE020 || D_002397EC == 0xE800 || D_002397EC == 0xE810)) {
        func_001B8BA0();
    }
    if (D_002397EC == 0 || D_002397EC == 0x1100 || D_002397EC == 0x4010 || D_002397EC == 0x4110 || D_002397EC == 0x4210 || D_002397EC == 0x5100 || D_002397EC == 0x5200 || D_002397EC == 0x2100 || D_002397EC == 0x2200) {
        func_001B8B40();
    }
}
