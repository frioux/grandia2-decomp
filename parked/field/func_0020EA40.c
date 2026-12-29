/* score 4010 - 3 instructions fewer than the disc, so the shape of the code differs */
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
extern s32 *gFieldWorkBuffer;
extern s32 gFldTreasurePool;
extern S20EA40Ids *D_0023AD1C;
extern s32 gFldTreasureTexList;
extern u32 *gFldTreasureTexRemap;
extern S23A918 gFldTreasureTexIds;
extern void FileChunkParse(void);
extern void MdlPoolSelect(s32 *);
extern void ChrModelRemapTextureIds(void *, u32 *, u32);
extern S20EA40Entry *FldTreasureModelAdd(void *, s32);

void FldTreasureModelsLoad(void) {
    S20EA40Entry *entry;
    s32 pos;
    s32 n;
    s32 i;
    u32 j;
    u32 k;

    gFldTreasureChunks = (S20EA40File *)gFieldWorkBuffer;
    pos = 0;
    n = 0;
    FileChunkParse();
    MdlPoolSelect(&gFldTreasurePool);
    for (i = 0; i < gFldTreasureChunks->count; i++) {
        if (gFldTreasureChunks->chunks[pos].tag == 0x594D4D44) {
            pos++;
            n++;
        }
        if (gFldTreasureChunks->chunks[pos].tag == 0x4C584947) {
            D_0023AD1C = gFldTreasureChunks->chunks[pos].data;
            pos++;
        }
        if (gFldTreasureChunks->chunks[pos].tag == 0x4D434A4E) {
            void *data = gFldTreasureChunks->chunks[pos].data;

            pos++;
            if (D_0023AD1C != 0) {
                for (j = 0; j < D_0023AD1C->count; j++) {
                    for (k = 0; k < gFldTreasureTexIds.count; k++) {
                        if (D_0023AD1C->ids[j] == gFldTreasureTexIds.slots[k]) {
                            gFldTreasureTexRemap[j] = k;
                            break;
                        }
                    }
                }
                *gFldTreasureTexRemap = D_0023AD1C->count;
                ChrModelRemapTextureIds(data, gFldTreasureTexRemap, D_0023AD1C->count);
            }
            D_0023AD1C = 0;
            entry = FldTreasureModelAdd(data, gFldTreasureTexList);
            entry->index = n;
            n++;
            entry->unkC = 0;
            entry->unk10 = 0;
        }
        if (gFldTreasureChunks->chunks[pos].tag == 0x5F53434D) {
            s16 *extra = gFldTreasureChunks->chunks[pos].data;

            if (*extra == 0) {
                entry->unk14 = 0;
            } else {
                entry->unk14 = extra;
            }
            pos++;
        }
    }
}
