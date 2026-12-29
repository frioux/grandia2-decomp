#include "common.h"
#include "field_text.h"
#include "field_item.h"

extern s32 *gMenuEntryLists;
extern s32 gMenuTextTexList;
extern s32 gMenuHeadingTexList;
extern u8 gFieldMenuOpen;
extern ItemRecord *gItemTable;

void MenuDrawItemDescription(s32 item, s32 page);

void MenuDrawListedItemDescription(s32 bank, s32 index) {
    MenuDrawItemDescription(gMenuEntryLists[bank * 256 + index], 0);
}

/* draws an item's help line */
void MenuDrawItemHelp(s32 row, s32 page) {
    TextRender r;
    ItemRecord *entry = gItemTable;

    entry += row;
    if (gFieldMenuOpen != 0 && page == 0) {
        r.texture = &gMenuHeadingTexList;
    } else {
        r.texture = &gMenuTextTexList;
    }
    r.page = page;
    r.width = 0x1E0;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x200;
    r.text = entry->help;
    TextRenderProportionalString(&r, 0x28);
}
