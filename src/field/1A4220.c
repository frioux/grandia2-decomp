#include "common.h"
#include "field_text.h"

extern s32 *gMenuEntryLists;
extern s32 gMenuTextTexList;
extern s32 gMenuHeadingTexList;
extern u8 gFieldMenuOpen;
extern u8 *mapModelTable;

void MenuDrawItemDescription(s32 arg0, s32 arg1);
void TextRenderProportionalString(TextRender *render, s32 length);

void MenuDrawListedItemDescription(s32 bank, s32 index) {
    MenuDrawItemDescription(gMenuEntryLists[bank * 256 + index], 0);
}

void MenuDrawItemHelp(s32 row, s32 page) {
    TextRender r;
    u8 *entry = mapModelTable;

    entry += row * 0x50;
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
    r.text = entry + 0x12;
    TextRenderProportionalString(&r, 0x28);
}
