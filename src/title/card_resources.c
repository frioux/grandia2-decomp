/*
 * The memory card screen's resources: the face textures, the text textures and
 * their first contents, the labels, and the order the faces are shown in.
 */
#include "common.h"
#include "slots.h"
#include "card.h"
#include "text.h"
#include "title_menu.h"

#define CARD_ARCHIVE 0xA0 /* the files of the screen */

extern NJS_TEXNAME titleTextTexNames[];
extern NJS_TEXNAME titleCardTextTexNames[];
extern struct NJS_TEXLIST titleTextTexList;
extern struct NJS_TEXLIST titleCardTextTexList;
extern struct NJS_TEXLIST titleCardTexList;
extern NJS_TEXINFO titleTextTexInfos[];
extern u8 *gCardFaceTextureData;
extern s32 titleTextWork;
extern u8 gCardNoNameText[];  /* the line shown for a file without a name */
extern char *gCardPortLabels[];
extern char *gCardMessages[];
extern s32 gCardPort;
extern s32 gCardMode;

extern s32 TitleLoadTexture();
extern s32 TitleAfsOpenRetry();
extern s32 TitleAfsReadStart();
extern s32 TitleAfsGetState();
extern u8 *TitleHeapAlloc();
extern s32 TitleHeapFree();
extern s32 CardLoadPalettes();
extern s32 CardLoadTextures();
extern s32 MenuBackgroundInit();
extern s32 TextFill();
extern void TextRenderSjisString();
extern void TextDrawSjisProportional();
extern void TextDrawSjis();

/* loads the seven faces from one file */
void CardLoadFaceTextures(void) {
    NJS_TEXINFO tex[8];
    s32 file = TitleAfsOpenRetry(CARD_ARCHIVE, 0xB);
    s32 sectors = (*(s32 (**)(s32))afsGetSectorsSlot)(file);
    u8 *p;
    s32 i;

    gCardFaceTextureData = TitleHeapAlloc(sectors << 11);
    TitleAfsReadStart(file, sectors, gCardFaceTextureData);
    while (TitleAfsGetState(file) != 3) {
    }
    (*(void (**)(s32))afsCloseSlot)(file);
    p = gCardFaceTextureData;
    p += 4;
    p += *(s32 *)p + 4;
    for (i = 0; i < 7; i++) {
        s32 size;
        s32 flags;
        s16 w;
        s16 h;

        p += 4;
        size = *(s32 *)p;
        p += 4;
        flags = *(s32 *)p;
        p += 4;
        w = *(s16 *)p;
        p += 2;
        h = *(s16 *)p;
        p += 2;
        titleSetTextureInfo(&tex[i], p, flags | 0x8000, w, h);
        titleSetTextureName(&titleTextTexNames[i], &tex[i], 0x8B000000 + i, TEXATTR_MEMORY);
        p += size - 8;
    }
    titleTextTexList.textures = titleTextTexNames;
    titleTextTexList.nbTexture = 7;
    TitleLoadTexture(&titleTextTexList);
    TitleHeapFree(gCardFaceTextureData);
}

/* makes the screen's text textures over the text work buffer */
s32 CardLoadResources(void) {
    s32 i;
    TextFill(titleTextWork, 0, 0x8000);
    CardLoadTextures();
    CardLoadPalettes();
    CardLoadFaceTextures();
    MenuBackgroundInit(0);
    titleSetTextureInfo(&titleTextTexInfos[0], titleTextWork, MENU_TEXFMT, 0x200, 0x20);
    titleSetTextureName(&titleCardTextTexNames[0], &titleTextTexInfos[0], 0x89100000, TEXATTR_MEMORY);
    titleSetTextureInfo(&titleTextTexInfos[2], titleTextWork, MENU_TEXFMT, 0x100, 0x20);
    titleSetTextureName(&titleCardTextTexNames[2], &titleTextTexInfos[2], 0x89100002, TEXATTR_MEMORY);
    titleSetTextureInfo(&titleTextTexInfos[3], titleTextWork, MENU_TEXFMT, 0x100, 0x20);
    titleSetTextureName(&titleCardTextTexNames[3], &titleTextTexInfos[3], 0x89100003, TEXATTR_MEMORY);
    titleSetTextureInfo(&titleTextTexInfos[1], titleTextWork, MENU_TEXFMT, 0x80, 0x20);
    titleSetTextureName(&titleCardTextTexNames[1], &titleTextTexInfos[1], 0x89100001, TEXATTR_MEMORY);
    titleCardTextTexList.textures = titleCardTextTexNames;
    for (i = 0; i < 8; i++) {
        titleSetTextureInfo(&titleTextTexInfos[4 + i], titleTextWork, MENU_TEXFMT, 0x200, 0x20);
        titleSetTextureName(&titleCardTextTexNames[4 + i], &titleTextTexInfos[4 + i], 0x89100004 + i, TEXATTR_MEMORY);
    }
    for (i = 0; i < 4; i++) {
        titleSetTextureInfo(&titleTextTexInfos[12 + i], titleTextWork, MENU_TEXFMT, 0x80, 0x20);
        titleSetTextureName(&titleCardTextTexNames[12 + i], &titleTextTexInfos[12 + i], 0x8910000C + i, TEXATTR_MEMORY);
    }
    for (i = 0; i < 2; i++) {
        titleSetTextureInfo(&titleTextTexInfos[16 + i], titleTextWork, MENU_TEXFMT, 0x40, 0x20);
        titleSetTextureName(&titleCardTextTexNames[16 + i], &titleTextTexInfos[16 + i], 0x89100010 + i, TEXATTR_MEMORY);
    }
    for (i = 0; i < 2; i++) {
        titleSetTextureInfo(&titleTextTexInfos[18 + i], titleTextWork, MENU_TEXFMT, 0x100, 0x20);
        titleSetTextureName(&titleCardTextTexNames[18 + i], &titleTextTexInfos[18 + i], 0x89100012 + i, TEXATTR_MEMORY);
    }
    titleCardTextTexList.nbTexture = 0x14;
    return TitleLoadTexture(&titleCardTextTexList);
}

/* draws a file's name, or a placeholder line */
void CardDrawSaveName(CardSummary *entry) {
    u8 *work = gCardNoNameText;
    TextRender info = {&titleCardTextTexList, 0, 0x200, 0x18, 0, 0, 0x200, entry->name};
    if (*(u8 *)info.text != 0) {
        TextRenderSjisString(&info, 0x20);
    } else {
        TextDrawSjisProportional(work, &titleCardTextTexList, 0, 0x200);
    }
}

void CardDrawPortLabel(s32 i) {
    TextDrawSjisProportional(gCardPortLabels[i], &titleCardTextTexList, 0xE, 0x80);
}

/* draws the fixed lines of the screen into their textures */
void CardSetupText(s32 skip) {
    s32 port = gCardPort;
    s32 unused[8];

    if (skip == 0) {
        gCardMode = CARD_MODE_BROWSE;
        TextDrawSjisProportional(gCardMessages[8], &titleCardTextTexList, 0xC, 0x80);
        TextDrawSjisProportional(gCardMessages[2], &titleCardTextTexList, 0x10, 0x40);
        TextDrawSjisProportional(gCardMessages[1], &titleCardTextTexList, 0xD, 0x80);
        TextDrawSjisProportional(gCardMessages[19], &titleCardTextTexList, 0x11, 0x40);
        TextDrawSjisProportional(gCardMessages[0], &titleCardTextTexList, 0x12, 0x100);
        TextDrawSjis(gCardMessages[11], &titleCardTextTexList, 0x13, 0x100);
        TextDrawSjisProportional(gCardMessages[9], &titleCardTextTexList, 0xA, 0x200);
        CardDrawPortLabel(port);
        NO_TAIL_CALL();
    }
}

void CardFreeTextures(void) {
    (*(s32 (**)(struct NJS_TEXLIST *))njReleaseTextureSlot)(&titleCardTexList);
    (*(s32 (**)(struct NJS_TEXLIST *))njReleaseTextureSlot)(&titleCardTextTexList);
    (*(s32 (**)(struct NJS_TEXLIST *))njReleaseTextureSlot)(&titleTextTexList);
}

typedef struct {
    s32 v[8];
} Ranks; /* one for each character */

extern Ranks gCardFaceRanks; /* each character's place in the line-up */

/* Bubble sorts `order` by the rank of each value. */
void CardSortByRank(s32 count, s32 *order) {
    Ranks rank = gCardFaceRanks;
    s32 n = count - 1;
    s32 last = -1;
    s32 i;
    s32 *p;
    s32 first;

    while (n >= 0) {
        first = 0;
        for (p = order, i = 1; n >= i; i++, p++) {
            s32 a = p[first];
            s32 b = p[1];

            if (rank.v[b] < rank.v[a]) {
                last = b; /* this and `first` fix the disc's registers */
                p[*&first] = last;
                last = i - 1;
                p[1] = a;
            }
        }
        n = last;
        last = -1;
    }
}
