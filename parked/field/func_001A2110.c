/* PARKED at score 1280: the disc walks the picture header with an unfolded
 * pointer (four additions) where this compiles to fixed offsets. */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0xC];
} Sprite;

typedef struct {
    u8 pad0[0x2C];
} Texture;

typedef struct {
    Sprite *entries;
    s32 count;
} Menu;

extern u8 *gSaveData;
extern Menu gMsgTexList;
extern Menu gMenuTexList;
extern Sprite gMsgTexNames[];
extern Sprite gMenuTexNames[];

void *FieldHeapAlloc(s32 size);
void FieldHeapFree(void *p);
s32 FieldAfsOpenRetry(s32 partition, s32 file);
void FieldAfsReadStart(s32 read, s32 sectors, void *buffer);
s32 FieldAfsGetState(s32 read);
void MenuLoadTexture(Menu *menu);

#define FileSectors(f) ((*(s32 (**)(s32))afsGetSectorsSlot)(f))
#define FileClose(f) ((*(void (**)(s32))afsCloseSlot)(f))
#define TextureLoad(t, pixels, format, w, h) ((*(void (**)(Texture *, void *, s32, s32, s32))njSetTextureInfoSlot)(t, pixels, format, w, h))
#define SpriteSet(s, t, id, scale) ((*(void (**)(Sprite *, Texture *, s32, s32))njSetTextureNameSlot)(s, t, id, scale))

void MenuLoadItemTextures(void) {
    void *buffer[8];
    Texture texture[8];
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 file = FieldAfsOpenRetry(0xA1, i + 2);
        s32 sectors = (*((s32 (**)(s32)) afsGetSectorsSlot))(file);
        buffer[i] = FieldHeapAlloc(sectors << 11);
        FieldAfsReadStart(file, sectors, buffer[i]);
        while (FieldAfsGetState(file) != 3) {
        }
        (*((void (**)(s32)) afsCloseSlot))(file);
        {
            u8 *p = ((u8 *) buffer[i]) + 0x18;
            s32 format;
            s16 width;
            s16 height;
            format = *((s32 *) p);
            p += 4;
            width = *((s16 *) p);
            p += 2;
            height = *((s16 *) p);
            p += 2;
            (*((s32 (**)()) njSetTextureInfoSlot))(&texture[i], p, format | 0x8000, width);
        }
        (*((void (**)(Sprite *, Texture *, s32, s32)) njSetTextureNameSlot))(&gMsgTexNames[i], &texture[i], 0x88000000 + i, 0x40800000);
    }
    gMsgTexList.entries = gMsgTexNames;
    gMsgTexList.count = 4;
    MenuLoadTexture(&gMsgTexList);
    for (i = 0; i < 4; i++) {
        FieldHeapFree(buffer[i]);
    }
    if ((gSaveData[0x53E] & 0xF) != 2) {
        for (i = 0; i < 5; i++) {
            s32 file = FieldAfsOpenRetry(0xA1, i + 6);
            s32 sectors = (*((s32 (**)(s32)) afsGetSectorsSlot))(file);
            buffer[i] = FieldHeapAlloc(sectors << 11);
            FieldAfsReadStart(file, sectors, buffer[i]);
            while (FieldAfsGetState(file) != 3) {
            }
            (*((void (**)()) afsCloseSlot))(file, texture);
            {
                u8 *p = ((u8 *) buffer[i]) + 0x18;
                s32 format;
                s16 width;
                s16 height;
                format = *((s32 *) p);
                p += 4;
                width = *((s16 *) p);
                p += 2;
                height = *((s16 *) p);
                p += 2;
                (*((void (**)(Texture *, void *, s32, s32, s32)) njSetTextureInfoSlot))(&texture[i], p, format | 0x8000, width, height);
            }
            (*((void (**)(Sprite *, Texture *, s32, s32)) njSetTextureNameSlot))(&gMenuTexNames[i], &texture[i], 0x89000000 + i, 0x40800000);
        }
        gMenuTexList.entries = gMenuTexNames;
        gMenuTexList.count = 5;
        MenuLoadTexture(&gMenuTexList);
        for (i = 0; i < 5; i++) {
            FieldHeapFree(buffer[i]);
        }
    }
}
