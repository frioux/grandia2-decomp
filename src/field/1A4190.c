#include "common.h"
#include "field_text.h"

extern s32 gMenuTextTexList;
extern s32 gMenuHeadingTexList;
extern u8 gFieldMenuOpen;
extern u8 *mapModelTable;

void TextRenderSjisString(TextRender *render, s32 length);

void MenuDrawItemDescription(s32 row, s32 page) {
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
    TextRenderSjisString(&r, 0x28);
}
