#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0xC];
} Item17E098;

typedef struct {
    u8 unk0[0x2C];
} Tex17E098;

typedef struct {
    Item17E098 *items;
    s32 count;
} List17E098;

extern Item17E098 titleTextTexNames[];
extern List17E098 titleTextTexList;
extern Tex17E098 titleTextTexInfos[];
extern s32 titleTextWork;
extern s32 gTitleCardWarningLines[];
extern s32 TitleLoadTexture();
extern void TextDrawSjisProportional();
extern s32 TextFill();

void TitleSetupCardWarning(s32 which) {
    s32 i;

    TextFill(titleTextWork, 0xFFFF, 0x8000);
    for (i = 0; i < 5; i++) {
        (*(void (**)(Tex17E098 *, s32, s32, s32, s32))njSetTextureInfoSlot)(&titleTextTexInfos[i], titleTextWork, 0x8902, 0x400, 0x20);
        (*(void (**)(Item17E098 *, Tex17E098 *, u32, u32))njSetTextureNameSlot)(&titleTextTexNames[i], &titleTextTexInfos[i], 0x8C000000 + i, 0x40800000);
    }
    titleTextTexList.items = titleTextTexNames;
    titleTextTexList.count = 5;
    TitleLoadTexture(&titleTextTexList);
    TextDrawSjisProportional(gTitleCardWarningLines[which * 4], &titleTextTexList, 0, 0x400);
    TextDrawSjisProportional(gTitleCardWarningLines[which * 4 + 1], &titleTextTexList, 1, 0x400);
    TextDrawSjisProportional(gTitleCardWarningLines[which * 4 + 2], &titleTextTexList, 2, 0x400);
    TextDrawSjisProportional(gTitleCardWarningLines[which * 4 + 3], &titleTextTexList, 3, 0x400);
    TextDrawSjisProportional(gTitleCardWarningLines[8], &titleTextTexList, 4, 0x400);
}
