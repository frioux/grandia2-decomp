#include "common.h"
#include "field_text.h"
#include "slots.h"

extern s32 gMenuHeadingTexList;
extern s32 gMenuNoHelpText;

s32 MsgTextCopy(u16 id, u8 *out, s32 boxed);
void TextDrawLine(TextRender *render);
void TextDrawSjisProportional(s32 file, void *slot, s32 offset, s32 size);

#define sysMemset (*(void *(**)(void *, s32, s32))memsetSlot)

void MenuDrawHelp(void) {
    TextRender r;
    u8 text[0x20];

    sysMemset(text, 0, 0x20);
    MsgTextCopy(0xE000, text, 0);
    r.texture = &gMenuHeadingTexList;
    r.page = 0;
    r.width = 0x200;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x200;
    r.text = text;
    if (text[0] != 0) {
        TextDrawLine(&r);
    } else {
        TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
    }
}
