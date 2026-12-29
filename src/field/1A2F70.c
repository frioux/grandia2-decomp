#include "common.h"
#include "slots.h"
#include "field_draw.h"

typedef struct {
    u8 pad0[0xC];
} Entry;

typedef struct {
    u8 pad0[0x2C];
} TexInfo;

typedef struct {
    Entry *entries;
    s32 count;
} TexList;

extern s32 gTextWork; /* texture of the menu parts */
extern TexInfo *gTextTexInfo;
extern TexList gMenuHeadingTexList;
extern Entry gMenuHeadingTexNames[];
extern s32 gMenuHeadingTexts[];

void TextFill(s32 texture, s32 value, s32 size);
void MenuLoadTexture(TexList *menu);
void TextDrawSjisProportional(s32 text, TexList *window, s32 line, s32 flags);
void MenuBackgroundInit(s32 arg);

/* makes the textures of the menu's command names and draws the fixed ones */
void MenuSetupCommandLabels(void) {
    TextFill(gTextWork, 0, 0x20000);
    njSetTextureInfo(gTextTexInfo, gTextWork, MENU_TEXFMT, 0x200, 0x20);
    njSetTextureName(&gMenuHeadingTexNames[0], gTextTexInfo, 0x89180000, TEXATTR_MEMORY);
    njSetTextureInfo(gTextTexInfo + 2, gTextWork, MENU_TEXFMT, 0x100, 0x20);
    njSetTextureName(&gMenuHeadingTexNames[2], gTextTexInfo + 2, 0x89180002, TEXATTR_MEMORY);
    njSetTextureInfo(gTextTexInfo + 3, gTextWork, MENU_TEXFMT, 0x100, 0x20);
    njSetTextureName(&gMenuHeadingTexNames[3], gTextTexInfo + 3, 0x89180003, TEXATTR_MEMORY);
    njSetTextureInfo(gTextTexInfo + 1, gTextWork, MENU_TEXFMT, 0x80, 0x20);
    njSetTextureName(&gMenuHeadingTexNames[1], gTextTexInfo + 1, 0x89180001, TEXATTR_MEMORY);
    gMenuHeadingTexList.entries = gMenuHeadingTexNames;
    gMenuHeadingTexList.count = 4;
    MenuLoadTexture(&gMenuHeadingTexList);
    TextDrawSjisProportional(gMenuHeadingTexts[0], &gMenuHeadingTexList, 1, 0x80);
    TextDrawSjisProportional(gMenuHeadingTexts[1], &gMenuHeadingTexList, 2, 0x100);
    TextDrawSjisProportional(gMenuHeadingTexts[2], &gMenuHeadingTexList, 3, 0x100);
    MenuBackgroundInit(0);
}

extern u16 gMenuPage;
extern TexList gMenuTextTexList;
extern Entry gMenuTextTexNames[];


void MenuFreeTextures(s32 a);

/* makes the textures of the text of the screen being shown */
void MenuSetupScreenLabels(void) {
    s32 i;

    TextFill(gTextWork, 0, 0x20000);
    MenuFreeTextures(0x81);
    gMenuTextTexList.entries = gMenuTextTexNames;
    switch (gMenuPage) {
    case 0xFFFF:
        {
        for (i = 0; i < 8; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.count = 8;
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        {
        for (i = 0; i < 7; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 19], gTextWork, MENU_TEXFMT, 0x40, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 19], &gTextTexInfo[i + 19], 0x89100013 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 19; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.count = 26;
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        {
        for (i = 0; i < 9; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 1; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 9], gTextWork, MENU_TEXFMT, 0x100, 0x100);
            njSetTextureName(&gMenuTextTexNames[i + 9], &gTextTexInfo[i + 9], 0x89100009 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.count = 10;
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        {
        for (i = 0; i < 6; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x40, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 16; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 6], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 6], &gTextTexInfo[i + 6], 0x89100006 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.count = 22;
        break;
    case 0x3000:
        {
        for (i = 0; i < 1; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x80, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 10; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 1], gTextWork, MENU_TEXFMT, 0x40, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 1], &gTextTexInfo[i + 1], i + 0x89100001, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 11; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 11], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 11], &gTextTexInfo[i + 11], 0x8910000B + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.count = 22;
        break;
    case 0x4000:
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        {
        for (i = 0; i < 14; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 1; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 14], gTextWork, MENU_TEXFMT, 0x200, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 14], &gTextTexInfo[i + 14], 0x8910000E + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 3; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 15], gTextWork, MENU_TEXFMT, 0x80, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 15], &gTextTexInfo[i + 15], 0x8910000F + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.count = 18;
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        {
        for (i = 0; i < 6; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 12], gTextWork, MENU_TEXFMT, 0x40, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 12], &gTextTexInfo[i + 12], 0x8910000C + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 12; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 3; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 18], gTextWork, MENU_TEXFMT, 0x80, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 18], &gTextTexInfo[i + 18], 0x89100012 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.count = 21;
        break;
    case 0x6000:
    case 0x6110:
    case 0x6200:
        {
        for (i = 0; i < 1; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x80, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.count = 1;
        break;
    case 0x7000:
        {
        for (i = 0; i < 13; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.count = 13;
        break;
    case 0xE000:
    case 0xE001:
    case 0xE002:
    case 0xE003:
    case 0xE010:
    case 0xE011:
    case 0xE020:
    case 0xE800:
    case 0xE810:
        {
        for (i = 0; i < 8; i++) {
            njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, 0x200, 0x20);
            njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x89100000 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 4; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 8], gTextWork, MENU_TEXFMT, 0x80, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 8], &gTextTexInfo[i + 8], 0x89100008 + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 2; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 12], gTextWork, MENU_TEXFMT, 0x40, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 12], &gTextTexInfo[i + 12], 0x8910000C + i, TEXATTR_MEMORY);
        }
        }
        {
        for (i = 0; i < 2; i++) {
            njSetTextureInfo(&gTextTexInfo[i + 14], gTextWork, MENU_TEXFMT, 0x100, 0x20);
            njSetTextureName(&gMenuTextTexNames[i + 14], &gTextTexInfo[i + 14], 0x8910000E + i, TEXATTR_MEMORY);
        }
        }
        gMenuTextTexList.count = 16;
        break;
    }
    do { /* matching quirk */
        MenuLoadTexture(&gMenuTextTexList);
    } while (0);
}
