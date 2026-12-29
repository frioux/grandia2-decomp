#include "common.h"
#include "slots.h"
#include "field_draw.h"

typedef struct {
    u8 pad0[0xC];
} Entry;

typedef struct {
    void *entries;
    s32 count;
} TexList;

extern s32 gTextWork;
extern u8 *gTextTexInfo; /* 0x2C bytes a texture */
extern TexList gTextTexList;
extern Entry gTextTexEntries[];
extern Entry gMenuShopStatusTexNames[];

void TextFill(s32 texture, s32 value, s32 size);
void MenuLoadTexture(TexList *menu);

static inline s32 button_offset(s32 i) {
    return (i + 2) * 0x2C;
}

void MenuSetupShopLabels(void) {
    s32 i;

    TextFill(gTextWork, 0, 0x20000);
    for (i = 0; i < 2; i++) {
        njSetTextureInfo(gTextTexInfo + i * 0x2C, gTextWork, MENU_TEXFMT, 0x200, 0x80);
        njSetTextureName(&gTextTexEntries[i], gTextTexInfo + i * 0x2C, 0x88100000 + i, TEXATTR_MEMORY);
    }
    for (i = 0; i < 2; i++) {
        njSetTextureInfo(gTextTexInfo + button_offset(i), gTextWork, MENU_TEXFMT, 0x20, 0x80);
        njSetTextureName(&gMenuShopStatusTexNames[i], gTextTexInfo + button_offset(i), 0x88100002 + i, TEXATTR_MEMORY);
    }
    do { /* matching quirk */
        gTextTexList.entries = gTextTexEntries;
        gTextTexList.count = 4;
        MenuLoadTexture(&gTextTexList);
    } while (0);
}
