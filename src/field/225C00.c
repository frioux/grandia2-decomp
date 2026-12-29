#include "common.h"
#include "slots.h"

typedef struct {
    u32 tag;
    void *data;
    s32 unk8;
} FileChunk;

typedef struct {
    s32 count;
    FileChunk chunks[1];
} FileChunks;

typedef struct {
    s32 flags;
    f32 unk4;
} MapSetting;

typedef struct {
    u8 pad0[0x44];
} TexEntry;

typedef struct {
    s32 unk0;
    s32 unk4;
    TexEntry *tex;
} S249790;

extern u8 *gSaveTimeOfDayPtr;
extern s32 gFieldTimeOfDayFileSize;
extern FileChunks *gFieldWorkBuffer;
extern s32 gFldSkyOn;
extern f32 gFldSkyWidth;
extern f32 gFldSkyHeight;
extern f32 gFldSkyOffsetV;
extern s8 gFldSkyRepeat;
extern FileChunks *gFldSkyChunkList;
extern s32 gFldSkyTexId;
extern s32 gFldSkyTexNum;
extern S249790 gFldSkyTexName;
extern void FileChunkParse(void *, s32, FileChunks *);
extern s32 TexEntryLoad(void *);
extern void TexMapIdAdd(s32);
extern TexEntry *TexEntryFindOrFree(s32);

void FldSkyFileLoad(void *file) {
    FileChunk *chunk;
    FileChunk *end;
    s32 *data;
    s32 index;
    s32 found;
    s32 loaded;
    TexEntry *tex;
    s32 *bank;
    s32 unused[2];

    gFldSkyWidth = 712.0f;
    gFldSkyHeight = 512.0f;
    gFldSkyRepeat = 16;
    gFldSkyOffsetV = 0.25f;
    gFldSkyOn = 1;
    gFldSkyChunkList = gFieldWorkBuffer;
    FileChunkParse(file, gFieldTimeOfDayFileSize, gFieldWorkBuffer);
    chunk = gFldSkyChunkList->chunks;
    index = *gSaveTimeOfDayPtr;
    end = chunk + gFldSkyChunkList->count;
    found = 0;
    loaded = 0;
    while (chunk < end) {
        if (chunk->tag == 0x48545344) {
            data = chunk->data;
            data = (s32 *) ((MapSetting *) data + index);
            if (((MapSetting *) data)->flags & 1) {
                gFldSkyRepeat = ((u8 *) data)[2];
                gFldSkyOffsetV = 0.5f - ((MapSetting *) data)->unk4;
            }
            chunk++;
        }
        if (chunk->tag == 0x594D4D44) {
            chunk++;
            found++;
        } else if (chunk->tag == 0x58494247) {
            if (found == index) {
                data = chunk->data;
                gFldSkyTexId = data[0];
                TexMapIdAdd(gFldSkyTexId);
                TexEntryLoad(data - 2);
                loaded = 1;
                break;
            }
            found++;
            chunk += 2;
        } else if (chunk->tag == 0x4332364C) {
            if (found == index) {
                data = chunk->data;
                bank = (*(s32 * (**) (s32)) memAllocSlot)(data[0]);
                (*(void (**)(s32 *, s32 *)) sysLzExpandSlot)(bank, data + 1);
                gFldSkyTexId = bank[2];
                TexMapIdAdd(gFldSkyTexId);
                TexEntryLoad(bank);
                (*(void (**)(s32 *)) memFreeSlot)(bank);
                loaded = 1;
                break;
            }
            chunk++;
            found++;
        } else {
            chunk++;
        }
    }
    gFldSkyOn = 0;
    if (loaded) {
        gFldSkyOn = 1;
        tex = TexEntryFindOrFree(gFldSkyTexId);
        gFldSkyTexNum = (u32) ((u8 *) tex - (u8 *) **(TexEntry ***) 0x1020BC) / 0x44;
    }
    gFldSkyTexName.unk0 = 0;
    gFldSkyTexName.unk4 = 0;
    gFldSkyTexName.tex = tex;
}
