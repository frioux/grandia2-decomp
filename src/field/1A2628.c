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

extern s32 gTextWork; /* texture of the menu parts */
extern u8 *gTextTexInfo; /* 0x2C bytes a part */
extern TexList gTextTexList;
extern Entry gTextTexEntries[];
extern Entry gMenuStatusTexNames[];
extern Entry gMenuStatusValueTexNames[];

void TextFill(s32 texture, s32 value, s32 size);
void MenuLoadTexture(TexList *menu);

static inline s32 button_offset1(s32 i) {
    return (i + 4) * 0x2C;
}

static inline s32 button_offset2(s32 i) {
    return (i + 6) * 0x2C;
}

/* makes the status textures: four wide, two small and four narrow ones */
void MenuSetupStatusLabels(void) {
    s32 i;

    TextFill(gTextWork, 0, 0x20000);
    for (i = 0; i < 4; i++) {
        njSetTextureInfo(gTextTexInfo + i * 0x2C, gTextWork, MENU_TEXFMT, 0x200, 0x80);
        njSetTextureName(&gTextTexEntries[i], gTextTexInfo + i * 0x2C, 0x88100000 + i, TEXATTR_MEMORY);
    }
    for (i = 0; i < 2; i++) {
        njSetTextureInfo(gTextTexInfo + button_offset1(i), gTextWork, MENU_TEXFMT, 0x100, 0x20);
        njSetTextureName(&gMenuStatusTexNames[i], gTextTexInfo + button_offset1(i), 0x88100004 + i, TEXATTR_MEMORY);
    }
    for (i = 0; i < 4; i++) {
        njSetTextureInfo(gTextTexInfo + button_offset2(i), gTextWork, MENU_TEXFMT, 0x20, 0x80);
        njSetTextureName(&gMenuStatusValueTexNames[i], gTextTexInfo + button_offset2(i), 0x88100006 + i, TEXATTR_MEMORY);
    }
    gTextTexList.entries = gTextTexEntries;
    gTextTexList.count = 0xA;
    MenuLoadTexture(&gTextTexList);
    NO_TAIL_CALL();
}
