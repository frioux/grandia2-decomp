#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0xC];
} TextureName;

typedef struct {
    u8 pad0[0x2C];
} Texture;

typedef struct {
    TextureName *entries;
    s32 count;
} TextureList;

extern u8 *gSaveData;
extern TextureList gMsgTexList;
extern TextureList gMenuTexList;
extern TextureName gMsgTexNames[];
extern TextureName gMenuTexNames[];

void *FieldHeapAlloc(s32 size);
void FieldHeapFree(void *p);
s32 FieldAfsOpenRetry(s32 partition, s32 file);
void FieldAfsReadStart(s32 read, s32 sectors, void *buffer);
s32 FieldAfsGetState(s32 read);
void MenuLoadTexture(TextureList *menu);

#define FileSectors(f) ((*(s32(**)(s32)) afsGetSectorsSlot)(f))
#define FileClose(f) ((*(void (**)(s32)) afsCloseSlot)(f))
#define TextureLoad(t, pixels, format, w, h)                                                                 \
    ((*(void (**)(Texture *, void *, s32, s32, s32)) njSetTextureInfoSlot)(t, pixels, format, w, h))
#define TextureSetName(s, t, id, scale)                                                                      \
    ((*(void (**)(TextureName *, Texture *, s32, s32)) njSetTextureNameSlot)(s, t, id, scale))

void MenuLoadItemTextures(void) {
    void *buffer[8];
    Texture texture[8];
    s32 i;
    s32 file;
    s32 sectors;
    u8 *p;
    s32 format;
    s32 width;
    s32 height;
    for (i = 0; i < 4; i++) {
        file = FieldAfsOpenRetry(0xA1, i + 2);
        sectors = FileSectors(file);
        buffer[i] = FieldHeapAlloc(sectors << 11);
        FieldAfsReadStart(file, sectors, buffer[i]);
        while (FieldAfsGetState(file) != 3) {
        }
        FileClose(file);
        p = buffer[i];
        p += 0x18;
        format = *(s32 *) p;
        p += 4;
        width = *(s16 *) p;
        p += 2;
        height = *(s16 *) p;
        p += 2;
        TextureLoad(&texture[i], p, format | 0x8000, width, height);
        TextureSetName(&gMsgTexNames[i], &texture[i], 0x88000000 + i, 0x40800000);
    }
    gMsgTexList.entries = gMsgTexNames;
    gMsgTexList.count = 4;
    MenuLoadTexture(&gMsgTexList);
    for (i = 0; i < 4; i++) {
        FieldHeapFree(buffer[i]);
    }
    if ((gSaveData[0x53E] & 0xF) != 2) {
        for (i = 0; i < 5; i++) {
            file = FieldAfsOpenRetry(0xA1, i + 6);
            sectors = FileSectors(file);
            buffer[i] = FieldHeapAlloc(sectors << 11);
            FieldAfsReadStart(file, sectors, buffer[i]);
            while (FieldAfsGetState(file) != 3) {
            }
            FileClose(file);
            p = buffer[i];
            p += 0x18;
            format = *(s32 *) p;
            p += 4;
            width = *(s16 *) p;
            p += 2;
            height = *(s16 *) p;
            p += 2;
            TextureLoad(&texture[i], p, format | 0x8000, width, height);
            TextureSetName(&gMenuTexNames[i], &texture[i], 0x89000000 + i, 0x40800000);
        }
        gMenuTexList.entries = gMenuTexNames;
        gMenuTexList.count = 5;
        MenuLoadTexture(&gMenuTexList);
        for (i = 0; i < 5; i++) {
            FieldHeapFree(buffer[i]);
        }
    }
}
