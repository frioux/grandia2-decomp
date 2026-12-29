#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0xC];
} Item17B830;

typedef struct {
    u8 unk0[0x2C];
} Tex17B830;

typedef struct {
    Item17B830 *items;
    s32 count;
} List17B830;

extern Item17B830 titleTextTexNames[];
extern List17B830 titleTextTexList;
extern u8 *gCardFaceTextureData;
extern s32 TitleLoadTexture();
extern s32 TitleAfsOpenRetry();
extern s32 TitleAfsReadStart();
extern s32 TitleAfsGetState();
extern u8 *TitleHeapAlloc();
extern s32 TitleHeapFree();

void CardLoadFaceTextures(void) {
    Tex17B830 tex[8];
    s32 file = TitleAfsOpenRetry(0xA0, 0xB);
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
        (*(void (**)(Tex17B830 *, u8 *, s32, s32, s32))njSetTextureInfoSlot)(&tex[i], p, flags | 0x8000, w, h);
        (*(void (**)(Item17B830 *, Tex17B830 *, u32, u32))njSetTextureNameSlot)(&titleTextTexNames[i], &tex[i], 0x8B000000 + i, 0x40800000);
        p += size - 8;
    }
    titleTextTexList.items = titleTextTexNames;
    titleTextTexList.count = 7;
    TitleLoadTexture(&titleTextTexList);
    TitleHeapFree(gCardFaceTextureData);
}
