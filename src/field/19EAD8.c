#include "common.h"
#include "slots.h"

extern void TextFill(s32, s32, s32);
extern s32 gTextWork;
extern s32 gTextSideBitmap;
extern s32 EvtScnrFlagGet(s32);
extern s32 gTextTexList;

void TextClear(void) {
    TextFill(gTextWork, 0, 0x20000);
    TextFill(gTextSideBitmap, 0, 0x2000);
}

void TextUpload(s32 arg0) {
    (*(s32 (**)(s32 *))njSetTextureSlot)(&gTextTexList);
    (*(s32 (**)(s32, s32, s32, s32))njReLoadTextureNumSlot)(arg0, gTextWork, 0x40000000, 0);
    if (EvtScnrFlagGet(0x8DF) != 0) {
        njReLoadTextureNum(arg0 + 2, gTextSideBitmap, 0x40000000, 0);
        return;
    }
    njReLoadTextureNum(arg0 + 6, gTextSideBitmap, 0x40000000, 0);
}
