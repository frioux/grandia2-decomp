#include "common.h"

extern volatile s32 D_002378C0; /* cleared before the page draws */
extern u8 gFieldMenuOpen;
extern u16 gMenuPage; /* which menu page is open: the high nibble is the menu */

void func_001BFE08(void);
void func_001AB5B0(void);
void MenuDrawCardPage(void);
void func_001AB630(void);
void func_001AB920(void);
void func_001ABB90(void);
void func_001ABEF0(void);
void func_001AC0B0(void);
void func_001AC5C0(void);
void func_001AC880(void);
void func_001AC9C0(void);

/* Draws the open page of the menu. */
void func_001ACFB8(void) {
    u8 unused[0x20]; /* the frame has room for this */

    D_002378C0 = 0;
    if (gFieldMenuOpen == 0) {
        return;
    }
    switch (gMenuPage) {
    case 0xFFFF:
        func_001BFE08();
        func_001AB5B0();
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        func_001AB630();
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        func_001AB920();
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        func_001ABB90();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        func_001ABEF0();
        break;
    case 0x4000:
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        func_001AC0B0();
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        func_001AC5C0();
        break;
    case 0x6000:
    case 0x6100:
    case 0x6110:
    case 0x6200:
        func_001AC880();
        break;
    case 0x7000:
        func_001AC9C0();
        break;
    case 0xE000:
    case 0xE001:
    case 0xE002:
    case 0xE003:
    case 0xE010:
    case 0xE011:
    case 0xE020:
    case 0xE800:
    case 0xE810:
        MenuDrawCardPage();
        break;
    }
}
