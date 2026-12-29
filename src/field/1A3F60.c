#include "common.h"
#include "field_text.h"
#include "field_item.h"

extern s32 gMenuHeadingTexList;
extern s32 gMenuNoHelpText;

void TextDrawSjisProportional(s32 file, void *slot, s32 offset, s32 size);

extern ItemRecord *gItemTable;
extern u16 gMenuPage;
extern s32 gShopScreen;
extern s32 gMenuTextTexList;
extern u8 gMsgTextColor; /* text colour */

/* draws the help line of a list entry, or the "nothing" line for an empty one */
void MenuDrawEntryName(u8 *entry) {
    TextRender r;

    r.texture = &gMenuHeadingTexList;
    r.page = 0;
    r.width = 0x200;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x200;
    r.text = entry + 0xC;
    if (entry[0xC] != 0) {
        TextRenderSjisString(&r, 0x20);
    } else {
        TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
    }
}

/* draws an item's name into text line `page`, greyed where it cannot be used */
void MenuDrawItemName(s32 item, s32 page) {
    TextRender r;
    ItemRecord *e = gItemTable;

    e += item;
    if (gMenuPage == 0) {
        if (e->use != ITEM_NONE && (e->type == 1 || e->type == 3 || e->type == 0xD)) {
            gMsgTextColor = 0xF;
        } else {
            gMsgTextColor = 0xE;
        }
    }
    if (gShopScreen != -1 && (gShopScreen & 0xFF) == 0) {
        gMsgTextColor = 0xE;
    }
    r.texture = &gMenuTextTexList;
    r.page = page;
    r.width = 0xD8;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x100;
    r.text = e;
    TextRenderSjisString(&r, 0x12);
    gMsgTextColor = 0xF;
}

extern s32 gMenuEntryListCounts[];
extern s32 *gMenuEntryLists;

/* draws the names of `count` items of list `page` from `start` on */
void MenuDrawItemList(s32 start, s32 count, s32 page, s32 row) {
    s32 max;
    s32 first;
    s32 i;
    s32 end;

    end = start + count;
    first = start;
    max = gMenuEntryListCounts[page];
    max = max < end ? max : end;
    for (i = 0; first < max; first++, i++) {
        MenuDrawItemName(gMenuEntryLists[page * 0x100 + first], row + i);
    }
}
