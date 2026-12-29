#include "common.h"
#include "field_draw.h"

extern void MenuTopDrawPage(void);
extern void MenuItemDrawPage(void);
extern void MenuSkillDrawPage(void);
extern void MenuEquipDrawPage(void);
extern void MenuStatusDrawPage(void);
extern void MenuUpgradeDrawTitle(void);
extern void MenuUpgradeDrawPage(void);
extern void MenuSetSkillDrawPage(void);
extern void MenuTacticsDrawPage(void);
extern void MenuOptionsDrawPage(void);
extern void MenuCardDrawPage(void);
extern volatile s32 gMenuFrame;
extern u16 gMenuPage;
extern void MenuTopDrawWindows(void);
extern void MenuItemDrawWindows(void);
extern void MenuSkillDrawWindows(void);
extern void MenuEquipDrawWindows(void);
extern void MenuStatusDrawWindows(void);
extern void MenuUpgradeDrawWindows(void);
extern void MenuSetSkillDrawWindows(void);
extern void MenuTacticsDrawWindows(void);
extern void MenuOptionsDrawWindows(void);
extern void MenuCardDrawWindows(void);
extern void MenuMemberPanelsUpdate(void);
extern void MenuDrawDescriptionWindow(void);
extern void MenuDrawDescriptionFrame(void);
extern void MenuDrawTotalsWindow(s32 arg);
extern void MenuMovingWindowDraw(MovingWindow *window, s32 arg);
extern MovingWindow *gMovingWindows;

/* draws one frame of the menu screen numbered in gMenuPage */
void MenuDrawPage(void) {
    gMenuFrame++;
    switch (gMenuPage) {
    case 0xFFFF:
        MenuTopDrawPage();
        break;
    case 0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        MenuItemDrawPage();
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        MenuSkillDrawPage();
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        MenuEquipDrawPage();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        MenuStatusDrawPage();
        break;
    case 0x4000:
        MenuUpgradeDrawTitle();
        /* fall through */
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        MenuUpgradeDrawPage();
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        MenuSetSkillDrawPage();
        break;
    case 0x6000:
        MenuTacticsDrawPage();
        break;
    case 0x7000:
        MenuOptionsDrawPage();
        break;
    case 0xE000:
    case 0xE001:
    case 0xE002:
    case 0xE003:
    case 0xE010:
    case 0xE011:
    case 0xE020:
        MenuCardDrawPage();
        break;
    case 0xE800:
    case 0xE810:
        MenuCardDrawPage();
        break;
    }
}

/* runs one frame of the menu screen numbered in gMenuPage: the windows, the screen, then what it shares with others */
void MenuDrawPageWindows(void) {
    MovingWindow *window;
    s32 i;

    if ((gMenuPage & 0xF000) != 0xE000) {
        window = gMovingWindows;
        for (i = 0; i < 8; i++, window++) {
            MenuMovingWindowDraw(window, 0);
        }
    }
    switch (gMenuPage) {
    case 0xFFFF:
        MenuTopDrawWindows();
        break;
    case 0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        MenuItemDrawWindows();
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        MenuSkillDrawWindows();
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        MenuEquipDrawWindows();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        MenuStatusDrawWindows();
        break;
    case 0x4000:
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        MenuUpgradeDrawWindows();
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        MenuSetSkillDrawWindows();
        break;
    case 0x6000:
    case 0x6100:
    case 0x6110:
    case 0x6200:
        MenuTacticsDrawWindows();
        break;
    case 0x7000:
        MenuOptionsDrawWindows();
        break;
    case 0xE000:
    case 0xE001:
    case 0xE002:
    case 0xE003:
    case 0xE010:
    case 0xE011:
    case 0xE020:
        MenuCardDrawWindows();
        break;
    case 0xE800:
    case 0xE810:
        break;
    }
    if (gMenuPage == 0xFFFF || gMenuPage == 0x100 || gMenuPage == 0x110 || gMenuPage == 0x120 || gMenuPage == 0x130 || gMenuPage == 0x1000 || gMenuPage == 0x1110 || gMenuPage == 0x1120 || gMenuPage == 0x2000 || gMenuPage == 0x3000 || gMenuPage == 0x5000) {
        MenuMemberPanelsUpdate();
    }
    if (gMenuPage == 0x130 || gMenuPage == 0x1100 || gMenuPage == 0x4010 || gMenuPage == 0x4110 || gMenuPage == 0x4210) {
        MenuDrawTotalsWindow(1);
    } else if (gMenuPage == 0xFFFF || gMenuPage == 0x1000 || gMenuPage == 0x2000 || gMenuPage == 0x4000 || gMenuPage == 0x4100 || gMenuPage == 0x4200 || gMenuPage == 0x5000) {
        MenuDrawTotalsWindow(0);
    }
    if (!(gMenuPage == 0x3000 || gMenuPage == 0x3100 || gMenuPage == 0 || gMenuPage == 0x1100 || gMenuPage == 0x2100 || gMenuPage == 0x2200 || gMenuPage == 0x4010 || gMenuPage == 0x4110 || gMenuPage == 0x4210 || gMenuPage == 0x5100 || gMenuPage == 0x5200 || gMenuPage == 0xE000 || gMenuPage == 0xE001 || gMenuPage == 0xE002 || gMenuPage == 0xE003 || gMenuPage == 0xE010 || gMenuPage == 0xE011 || gMenuPage == 0xE020 || gMenuPage == 0xE800 || gMenuPage == 0xE810)) {
        MenuDrawDescriptionWindow();
    }
    if (gMenuPage == 0 || gMenuPage == 0x1100 || gMenuPage == 0x4010 || gMenuPage == 0x4110 || gMenuPage == 0x4210 || gMenuPage == 0x5100 || gMenuPage == 0x5200 || gMenuPage == 0x2100 || gMenuPage == 0x2200) {
        MenuDrawDescriptionFrame();
    }
}
