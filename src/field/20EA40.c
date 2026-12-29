#include "common.h"

typedef struct {
    u32 tag;
    void *data;
    s32 unk8;
} S20EA40Chunk;

typedef struct {
    s32 count;
    S20EA40Chunk chunks[1];
} S20EA40File;

typedef struct {
    u32 count;
    u32 ids[1];
} S20EA40Ids;

typedef struct {
    s32 index;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    void *unk14;
} S20EA40Entry;

typedef struct {
    u32 count;
    s32 slots[1];
} S23A918;

extern S20EA40File *gFldTreasureChunks;
extern S20EA40File *gFieldWorkBuffer;
extern s32 gFldTreasurePool;
extern S20EA40Ids *gFldTreasureChunkTexIds;
extern s32 gFldTreasureTexList;
extern S20EA40Ids *gFldTreasureTexRemap;
extern S23A918 gFldTreasureTexIds;
extern void FileChunkParse(void *, s32, void *);
extern s32 MdlPoolSelect(s32 *);
extern void ChrModelRemapTextureIds(void *, S20EA40Ids *);
extern S20EA40Entry *FldTreasureModelAdd(void *, s32);

void FldTreasureModelsLoad(void *data, s32 size) {
    S20EA40Entry *entry;
    s32 chunk;
    s32 id;
    void *model;
    u32 i;
    u32 j;

    gFldTreasureChunks = gFieldWorkBuffer;
    chunk = 0;
    id = 0;
    FileChunkParse(data, size, gFldTreasureChunks);
    MdlPoolSelect(&gFldTreasurePool);
    for (i = 0; (s32) i < gFldTreasureChunks->count; i++) {
        if (gFldTreasureChunks->chunks[chunk].tag == 0x594D4D44) {
            chunk++;
            id++;
        }
        if (gFldTreasureChunks->chunks[chunk].tag == 0x4C584947) {
            gFldTreasureChunkTexIds = gFldTreasureChunks->chunks[chunk].data;
            chunk++;
        }
        if (gFldTreasureChunks->chunks[chunk].tag == 0x4D434A4E) {
            model = gFldTreasureChunks->chunks[chunk].data;
            if (gFldTreasureChunkTexIds != NULL) {
                for (i = 0; i < gFldTreasureChunkTexIds->count; i++) {
                    for (j = 0; j < gFldTreasureTexIds.count; j++) {
                        if (gFldTreasureChunkTexIds->ids[i] == gFldTreasureTexIds.slots[j]) {
                            gFldTreasureTexRemap->ids[i] = j;
                            break;
                        }
                    }
                }
                gFldTreasureTexRemap->count = gFldTreasureChunkTexIds->count;
                ChrModelRemapTextureIds(model, gFldTreasureTexRemap);
            }
            gFldTreasureChunkTexIds = NULL;
            entry = FldTreasureModelAdd(model, gFldTreasureTexList);
            entry->index = id;
            id++;
            entry->unkC = 0;
            entry->unk10 = 0;
            chunk++;
        }
        if (gFldTreasureChunks->chunks[chunk].tag == 0x5F53434D) {
            if (*(s16 *) gFldTreasureChunks->chunks[chunk].data == 0) {
                entry->unk14 = NULL;
            } else {
                entry->unk14 = gFldTreasureChunks->chunks[chunk].data;
            }
            chunk++;
        }
    }
}
