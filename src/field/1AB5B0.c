#include "common.h"
#include "field_menu_state.h"

extern void TextDrawSjisProportional();
void MenuSetupScreenLabels(void);
void MenuDrawHelp(void);
void MenuMemberPanelsInit(void);
s32 MenuMemberPanelSetState(s32 a, s32 b, s32 c);
extern s32 gMenuScreenNameTexts[];
extern s32 gMenuTextTexList;

/* draws the names of the eight screens on the menu's first page */
void MenuTopSetupText(void) {
    s32 i;

    MenuSetupScreenLabels();
    MenuMemberPanelsInit();
    MenuMemberPanelSetState(4, 0x10, 1);
    for (i = 0; i < 8; i++) {
        TextDrawSjisProportional(gMenuScreenNameTexts[i], &gMenuTextTexList, i, 0x100);
    }
    MenuDrawHelp();
}

extern u8 *gMenuItemHeadingText;
extern u8 *gMenuItemUseTitleText;
extern u8 *gMenuItemPage130TitleText;
extern u8 *gMenuItemTitleText;
extern s32 *gMenuEntryLists;  /* the items listed, 256 to a page */
extern u8 *gMenuStatTexts[];
extern u16 gMenuPage; /* which screen is open */
extern s32 gMenuListTop[];

void MenuDrawItemName(s32 item, s32 page);
void MenuDrawItemList(s32 start, s32 count, s32 page, s32 row);
void MenuDrawItemDescription(s32 row, s32 page);
void MenuDrawLabel(s32 index, s32 arg1);
void MenuBuildItemLists(s32 arg0);
s32 MenuWindowSlide(s32 a, s32 b, s32 c);

/* Draws the item screen that is open, with the description of the item under
 * the cursor. */
void MenuItemSetupText(void) {
    s32 page = gMenuState.item.page;
    s32 row = gMenuState.item.row;

    switch (gMenuPage) {
    case 0:
        MenuBuildItemLists(0);
        TextDrawSjisProportional(gMenuItemHeadingText, &gMenuTextTexList, 0x13, 0x40);
        TextDrawSjisProportional(gMenuItemTitleText, &gMenuTextTexList, 0, 0x100);
        MenuDrawLabel(page, 1);
        MenuDrawItemList(gMenuListTop[0], 0x10, page, 3);
        MenuDrawItemDescription(gMenuEntryLists[(page << 8) + row], 0);
        break;
    case 0x100:
    case 0x110:
        MenuWindowSlide(0, 2, 1);
        TextDrawSjisProportional(gMenuItemUseTitleText, &gMenuTextTexList, 1, 0x100);
        MenuDrawItemName(gMenuEntryLists[(page << 8) + row], 2);
        MenuDrawItemDescription(gMenuEntryLists[(page << 8) + row], 0);
        break;
    case 0x120: {
        s32 i;

        MenuWindowSlide(0, 2, 1);
        for (i = 0; i < 6; i++) {
            TextDrawSjisProportional(gMenuStatTexts[i], &gMenuTextTexList, i + 0x14, 0x40);
        }
        TextDrawSjisProportional(gMenuItemUseTitleText, &gMenuTextTexList, 1, 0x100);
        MenuDrawItemName(gMenuEntryLists[(page << 8) + row], 2);
        MenuDrawItemDescription(gMenuEntryLists[(page << 8) + row], 0);
        break;
    }
    case 0x130:
        TextDrawSjisProportional(gMenuItemPage130TitleText, &gMenuTextTexList, 1, 0x100);
        MenuDrawItemName(gMenuEntryLists[(page << 8) + row], 2);
        MenuDrawItemDescription(gMenuEntryLists[(page << 8) + row], 0);
        break;
    }
}
