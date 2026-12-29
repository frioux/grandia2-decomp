// Parked: score 1390. One more value is live across the loops than on the disc.
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 unk0[0xC];
} Item17B9B8;
typedef struct  {
    u8 unk0[0x2C];
} Tex17B9B8;
typedef struct  {
    Item17B9B8 *items;
    s32 count;
} List17B9B8;
extern Item17B9B8 titleCardTextTexNames[];
extern List17B9B8 titleCardTextTexList;
extern Tex17B9B8 titleTextTexInfos[];
extern Tex17B9B8 D_0018AE04;
extern Tex17B9B8 D_0018AE5C;
extern s32 titleTextWork;
extern s32 TitleLoadTexture();
extern s32 CardLoadPalettes();
extern s32 CardLoadTextures();
extern void CardLoadFaceTextures(void);
extern s32 MenuBackgroundInit();
extern s32 TextFill();

void CardLoadResources(void) {
    s32 i;
    TextFill(titleTextWork, 0, 0x8000);
    CardLoadTextures();
    CardLoadPalettes();
    CardLoadFaceTextures();
    MenuBackgroundInit(0);
    (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&titleTextTexInfos[0], titleTextWork, 0x8902, 0x200, 0x20);
    (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&titleCardTextTexNames[0], &titleTextTexInfos[0], 0x89100000, 0x40800000);
    (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&titleTextTexInfos[0x3], titleTextWork, 0x8902, 0x100, 0x20);
    (*((s32 (**)()) njSetTextureNameSlot))(&titleCardTextTexNames[2], &titleTextTexInfos[2], 0x89100002, 0x40800000, i);
    (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&D_0018AE5C, titleTextWork, 0x8902, 0x100, 0x20);
    (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&titleCardTextTexNames[3], &D_0018AE5C, 0x89100003, 0x40800000);
    (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&D_0018AE04, titleTextWork, 0x8902, 0x80, 0x20);
    (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&titleCardTextTexNames[1], &D_0018AE04, 0x89100001, 0x40800000);
    titleCardTextTexList.items = titleCardTextTexNames;
    for (i = 0; i < 8; i++) {
        (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&titleTextTexInfos[4 + i], titleTextWork, 0x8902, 0x200, 0x20);
        (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&titleCardTextTexNames[4 + i], &titleTextTexInfos[4 + i], 0x89100004 + i, 0x40800000);
    }
    for (i = 0; i < 4; i++) {
        (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&titleTextTexInfos[12 + i], titleTextWork, 0x8902, 0x80, 0x20);
        (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&titleCardTextTexNames[12 + i], &titleTextTexInfos[12 + i], 0x8910000C + i, 0x40800000);
    }
    for (i = 0; i < 2; i++) {
        (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&titleTextTexInfos[16 + i], titleTextWork, 0x8902, 0x40, 0x20);
        (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&titleCardTextTexNames[16 + i], &titleTextTexInfos[16 + i], 0x89100010 + i, 0x40800000);
    }
    for (i = 0; i < 2; i++) {
        (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&titleTextTexInfos[18 + i], titleTextWork, 0x8902, 0x100, 0x20);
        (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&titleCardTextTexNames[18 + i], &titleTextTexInfos[18 + i], 0x89100012 + i, 0x40800000);
    }
    titleCardTextTexList.count = 0x14;
    do {
        TitleLoadTexture(&titleCardTextTexList);
    }
    while (0);
}
