#include "common.h"
#include "slots.h"

extern void TextFill(s32, s32, s32);
extern s32 gTextWork;
extern s32 D_00236E7C;
extern s32 EvtScnrFlagGet(s32);
extern s32 D_002397C8;

void TextClear(void) {
    TextFill(gTextWork, 0, 0x20000);
    TextFill(D_00236E7C, 0, 0x2000);
}

void TextUpload(s32 arg0) {
    (*(s32 (**)(s32 *))njSetTextureSlot)(&D_002397C8);
    (*(s32 (**)(s32, s32, s32, s32))njReLoadTextureNumSlot)(arg0, gTextWork, 0x40000000, 0);
    if (EvtScnrFlagGet(0x8DF) != 0) {
        njReLoadTextureNum(arg0 + 2, D_00236E7C, 0x40000000, 0);
        return;
    }
    njReLoadTextureNum(arg0 + 6, D_00236E7C, 0x40000000, 0);
}
