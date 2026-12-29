#include "common.h"
#include "slots.h"
#include "field_draw.h"

void TextFill(s32 texture, s32 value, s32 size);
extern s32 gTextWork;
extern s32 gTextSideBitmap;
s32 EvtScnrFlagGet(s32 flag);
extern s32 gTextTexList;

void TextClear(void) {
    TextFill(gTextWork, 0, 0x20000);
    TextFill(gTextSideBitmap, 0, 0x2000);
}

/* copies both text bitmaps to their textures, from texture `page` on */
void TextUpload(s32 page) {
    (*(s32 (**)(s32 *))njSetTextureSlot)(&gTextTexList);
    (*(s32 (**)(s32, s32, s32, s32))njReLoadTextureNumSlot)(page, gTextWork, NJD_TEXATTR_TYPE_MEMORY, 0);
    if (EvtScnrFlagGet(0x8DF) != 0) {
        njReLoadTextureNum(page + 2, gTextSideBitmap, NJD_TEXATTR_TYPE_MEMORY, 0);
        return;
    }
    njReLoadTextureNum(page + 6, gTextSideBitmap, NJD_TEXATTR_TYPE_MEMORY, 0);
}
