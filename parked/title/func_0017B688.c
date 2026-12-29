// Parked: score 20. The second shift of the allocation size is not in the delay slot on the disc.
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 unk0[0xC];
} Item17B688;
typedef struct  {
    u8 unk0[0x2C];
} Tex17B688;
typedef struct  {
    Item17B688 *items;
    s32 count;
} List17B688;
extern Item17B688 titleCardTexNames[];
extern List17B688 titleCardTexList;
extern s32 TitleLoadTexture();
extern s32 TitleAfsOpenRetry();
extern s32 TitleAfsReadStart(s32, s32, u8 *);
extern s32 TitleAfsGetState();
extern u8 *TitleHeapAlloc(s32);
extern s32 TitleHeapFree();

inline int inline_fn(s64 arg0) {
    return 16 * arg0;
}

void CardLoadTextures(void) {
    u8 *buffers[8];
    Tex17B688 tex[8];
    s32 i;
    for (i = 0; i < 7; i++) {
        s32 file = TitleAfsOpenRetry(0xA0, i + 4);
        s64 sectors = (*((s64 (**)(s32)) afsGetSectorsSlot))(file);
        u8 *p;
        s32 flags;
        s16 w;
        s16 h;
        buffers[i] = TitleHeapAlloc(128 * inline_fn(sectors));
        TitleAfsReadStart(file, sectors, buffers[i]);
        while (TitleAfsGetState(file) != 3) {
        }
        (*((void (**)(s32)) afsCloseSlot))(file);
        p = buffers[i];
        p += 0x18;
        flags = *((s32 *) p);
        p += 4;
        w = *((s16 *) p);
        p += 2;
        h = *((s16 *) p);
        p += 2;
        (*((void (**)(Tex17B688 *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(&tex[i], p, flags | 0x8000, w, h);
        (*((void (**)(Item17B688 *, Tex17B688 *, u32, u32)) njSetTextureNameSlot))(&titleCardTexNames[i], &tex[i], 0x89000000 + i, 0x40800000);
    }
    titleCardTexList.items = titleCardTexNames;
    titleCardTexList.count = 7;
    TitleLoadTexture(&titleCardTexList);
    for (i = 0; i < 7; i++) {
        TitleHeapFree(buffers[i]);
    }
}
