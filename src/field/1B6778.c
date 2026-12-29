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
extern volatile s32 gMenuFrame;
extern u16 gMenuPage;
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
extern MovingWindow *gMovingWindows;

/* draws one frame of the menu screen numbered in gMenuPage */
void func_001B6778(void) {
    gMenuFrame++;
    switch (gMenuPage) {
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

/* runs one frame of the menu screen numbered in gMenuPage: the windows, the screen, then what it shares with others */
void func_001B6A58(void) {
    MovingWindow *window;
    s32 i;

    if ((gMenuPage & 0xF000) != 0xE000) {
        window = gMovingWindows;
        for (i = 0; i < 8; i++, window++) {
            func_001BF728(window, 0);
        }
    }
    switch (gMenuPage) {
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
    if (gMenuPage == 0xFFFF || gMenuPage == 0x100 || gMenuPage == 0x110 || gMenuPage == 0x120 || gMenuPage == 0x130 || gMenuPage == 0x1000 || gMenuPage == 0x1110 || gMenuPage == 0x1120 || gMenuPage == 0x2000 || gMenuPage == 0x3000 || gMenuPage == 0x5000) {
        func_001BDD68();
    }
    if (gMenuPage == 0x130 || gMenuPage == 0x1100 || gMenuPage == 0x4010 || gMenuPage == 0x4110 || gMenuPage == 0x4210) {
        func_001B8D10(1);
    } else if (gMenuPage == 0xFFFF || gMenuPage == 0x1000 || gMenuPage == 0x2000 || gMenuPage == 0x4000 || gMenuPage == 0x4100 || gMenuPage == 0x4200 || gMenuPage == 0x5000) {
        func_001B8D10(0);
    }
    if (!(gMenuPage == 0x3000 || gMenuPage == 0x3100 || gMenuPage == 0 || gMenuPage == 0x1100 || gMenuPage == 0x2100 || gMenuPage == 0x2200 || gMenuPage == 0x4010 || gMenuPage == 0x4110 || gMenuPage == 0x4210 || gMenuPage == 0x5100 || gMenuPage == 0x5200 || gMenuPage == 0xE000 || gMenuPage == 0xE001 || gMenuPage == 0xE002 || gMenuPage == 0xE003 || gMenuPage == 0xE010 || gMenuPage == 0xE011 || gMenuPage == 0xE020 || gMenuPage == 0xE800 || gMenuPage == 0xE810)) {
        func_001B8BA0();
    }
    if (gMenuPage == 0 || gMenuPage == 0x1100 || gMenuPage == 0x4010 || gMenuPage == 0x4110 || gMenuPage == 0x4210 || gMenuPage == 0x5100 || gMenuPage == 0x5200 || gMenuPage == 0x2100 || gMenuPage == 0x2200) {
        func_001B8B40();
    }
}
