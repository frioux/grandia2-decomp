#include "common.h"

extern volatile s32 gMenuFrame; /* cleared before the page draws */
extern u8 gFieldMenuOpen;
extern u16 gMenuPage; /* which menu page is open: the high nibble is the menu */

void MenuWindowsSetup(void);
void MenuTopSetupText(void);
void MenuCardSetupText(void);
void MenuItemSetupText(void);
void MenuSkillSetupText(void);
void MenuEquipSetupText(void);
void MenuStatusSetupText(void);
void MenuUpgradeSetupText(void);
void MenuSetSkillSetupText(void);
void MenuTacticsSetupText(void);
void MenuOptionsSetupText(void);

/* Draws the open page of the menu. */
void MenuSetupPageText(void) {
    u8 unused[0x20]; /* the frame has room for this */

    gMenuFrame = 0;
    if (gFieldMenuOpen == 0) {
        return;
    }
    switch (gMenuPage) {
    case 0xFFFF:
        MenuWindowsSetup();
        MenuTopSetupText();
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        MenuItemSetupText();
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        MenuSkillSetupText();
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        MenuEquipSetupText();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        MenuStatusSetupText();
        break;
    case 0x4000:
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        MenuUpgradeSetupText();
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        MenuSetSkillSetupText();
        break;
    case 0x6000:
    case 0x6100:
    case 0x6110:
    case 0x6200:
        MenuTacticsSetupText();
        break;
    case 0x7000:
        MenuOptionsSetupText();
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
        MenuCardSetupText();
        break;
    }
}
