#include "common.h"
#include "field_menu_state.h"

/* What the menu knows of a memory card, past its first 0x14 bytes. */
typedef struct {
    u8 pad0[0x26];
    u16 free; /* room left; a new save needs 0x82 */
} CardSpace;

typedef struct {
    u32 state; /* 0: no save in this place */
    u8 pad4[0x38];
} CardEntry;

extern s32 gMenuCardSaveEmpty;
extern s32 gMenuCardSlotTexts[];
extern s32 gMenuCardText[];
extern u8 gMenuTextTexList[];
extern u16 gMenuPage;
extern CardEntry *gMenuSaveList;

void TextDrawSjis(s32 text, u8 *window, s32 line, s32 flags);
void TextDrawSjisProportional(s32 text, u8 *window, s32 line, s32 flags);
void MenuDrawHelp(void);
void MenuDrawEntryName(CardEntry *entry, CardSpace *card);
u8 *McGetWork(s32 id);

/* Names the memory card slot the page is for. */
void MenuDrawCardMessage(s32 slot) {
    TextDrawSjisProportional(gMenuCardSlotTexts[slot], gMenuTextTexList, 10, 0x80);
}

/* The texts of the memory card pages, 0xE000 to 0xE810. */
void MenuCardSetupText(void) {
    s32 slot = gMenuState.card.port;
    s32 row = gMenuState.card.row;
    CardSpace *card = (CardSpace *)(McGetWork(slot) + 0x14);

    switch (gMenuPage) {
    case 0xE000:
        TextDrawSjisProportional(gMenuCardText[3], gMenuTextTexList, 8, 0x80);
        TextDrawSjisProportional(gMenuCardText[2], gMenuTextTexList, 12, 0x40);
        TextDrawSjisProportional(gMenuCardText[1], gMenuTextTexList, 9, 0x80);
        TextDrawSjisProportional(gMenuCardText[19], gMenuTextTexList, 13, 0x40);
        TextDrawSjisProportional(gMenuCardText[0], gMenuTextTexList, 14, 0x100);
        TextDrawSjis(gMenuCardText[7], gMenuTextTexList, 15, 0x100);
        MenuDrawHelp();
        MenuDrawCardMessage(slot);
    case 0xE001:
        TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
        if (gMenuPage == 0xE000) {
            TextDrawSjisProportional(gMenuCardText[12], gMenuTextTexList, 11, 0x80);
        } else {
            TextDrawSjisProportional(gMenuCardText[13], gMenuTextTexList, 11, 0x80);
        }
        break;
    case 0xE010:
    case 0xE011:
        if (gMenuSaveList[row].state == 0) {
            TextDrawSjisProportional(gMenuCardText[6], gMenuTextTexList, 6, 0x200);
            gMenuCardSaveEmpty = 1;
        } else if (card->free < 0x82) {
            TextDrawSjisProportional(gMenuCardText[14], gMenuTextTexList, 6, 0x200);
            gMenuPage = (gMenuPage | 2) & 0xF00F;
        } else {
            TextDrawSjisProportional(gMenuCardText[5], gMenuTextTexList, 6, 0x200);
            gMenuCardSaveEmpty = 0;
        }
        break;
    case 0xE800:
        MenuDrawEntryName(&gMenuSaveList[row], card);
        TextDrawSjisProportional(gMenuCardText[8], gMenuTextTexList, 8, 0x80);
        TextDrawSjisProportional(gMenuCardText[2], gMenuTextTexList, 12, 0x40);
        TextDrawSjisProportional(gMenuCardText[1], gMenuTextTexList, 9, 0x80);
        TextDrawSjisProportional(gMenuCardText[19], gMenuTextTexList, 13, 0x40);
        TextDrawSjisProportional(gMenuCardText[0], gMenuTextTexList, 14, 0x100);
        TextDrawSjis(gMenuCardText[11], gMenuTextTexList, 15, 0x100);
        TextDrawSjisProportional(gMenuCardText[9], gMenuTextTexList, 6, 0x200);
        TextDrawSjisProportional(gMenuCardText[12], gMenuTextTexList, 11, 0x80);
        MenuDrawCardMessage(slot);
        break;
    case 0xE810:
        TextDrawSjisProportional(gMenuCardText[10], gMenuTextTexList, 6, 0x200);
        break;
    case 0xE002:
    case 0xE003:
        TextDrawSjisProportional(gMenuCardText[14], gMenuTextTexList, 6, 0x200);
        break;
    case 0xE020:
    case 0xE021:
        TextDrawSjisProportional(gMenuCardText[21], gMenuTextTexList, 6, 0x200);
        break;
    }
}
