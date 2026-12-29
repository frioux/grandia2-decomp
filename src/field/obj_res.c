/*
 * The models of the treasures on the maps: the pool they are loaded into once
 * and kept in, and the loader.
 */

#include "common.h"
#include "field_chunk.h"
#include "field_heap.h"
#include "field_parts.h"
#include "field_mdlpool.h"
#include "field_msg.h"
#include "field_read.h"
#include "field_tex.h"
#include "slots.h"

/* the common archive's partition, and the files of it read here */
#define TREASURE_PARTITION   0x82
#define TREASURE_FILE_TEX    2
#define TREASURE_FILE_MODELS 3

#define TREASURE_BUFFER_SIZE 0x60000
#define TREASURE_POOL_SIZE   0x10000 /* the last 0x100 for gFldTreasureTexRemap */

typedef struct {
    s32 textures;
    s32 models;
} TreasureReads;

extern u8 *gFldTreasureBuffer;
extern u8 *gFldTreasureBufferEnd;
extern MdlPool gFldTreasurePool;
extern TexIds *gFldTreasureTexRemap;    /* for each texture of the model at hand, its place in the list below */
extern TexIds gFldTreasureTexIds;       /* the textures of all of them */
extern TexList *gFldTreasureTexList;
extern u32 gFldTreasureLoadStep;
extern FileChunkTable *gFieldWorkBuffer;
extern FileChunkTable *gFldTreasureChunks;
extern TreasureReads gFldTreasureReads;
extern TexIds *gFldTreasureChunkTexIds;

extern void *FieldStaticAlloc32(s32 size);
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern void ChrModelRemapTextureIds(NJS_OBJECT *tree, TexIds *remap);

void FldTreasureModelsLoad(void *data, s32 size);
PoolModel *FldTreasureModelAdd(NJS_OBJECT *tree, TexList *textures);

#define VEC_SUFFIX ObjRes
#include "field_vec_funcs.h"

void FldTreasureBufferAlloc(void) {
    u8 *buffer = FieldStaticAlloc32(TREASURE_BUFFER_SIZE);

    gFldTreasureBuffer = buffer;
    gFldTreasureBufferEnd = buffer + TREASURE_BUFFER_SIZE;
}

u32 *FldTreasurePoolInit(u32 *memory) {
    MdlPoolSelect(&gFldTreasurePool);
    gFldTreasurePool.modelCapacity = 70;
    gFldTreasurePool.chrCapacity = 0x80;
    gFldTreasurePool.nodeCapacity = 0x100;
    gFldTreasurePool.wordCapacity = 400;
    gFldTreasurePool.qwordCapacity = 80;
    gFldTreasurePool.texSlotCapacity = 100;
    return MdlPoolLayout(memory, memory + 0x3000);
}

void FldTreasureModelInit(void) {
    u8 *memory;

    FldTreasureBufferAlloc();
    memory = FieldStaticAlloc32(TREASURE_POOL_SIZE);
    FldTreasurePoolInit((u32 *) memory);
    gFldTreasureTexRemap = (TexIds *) (memory + TREASURE_POOL_SIZE - 0x100);
}

/* where the models are read to: an allocator for FieldReadStart */
void *FldTreasureBufferGet(void) {
    return gFldTreasureBuffer;
}

static inline void FldTreasureTexIdAdd(TexChunk *chunk) {
    s32 n = gFldTreasureTexIds.count;

    gFldTreasureTexIds.count = n + 1;
    gFldTreasureTexIds.ids[n] = chunk->id;
}

/* loads the textures of a file and makes the list of them all */
void FldTreasureTexLoad(u8 *data, s32 size) {
    u8 *end = data + size;
    TexChunk *chunk;
    TexChunk *unpacked;

    gFldTreasureTexIds.count = 0;
    while (data < end && ((TexChunk *) data)->tag != 0) {
        chunk = (TexChunk *) data;
        if (chunk->tag == TEX_CHUNK_GBIX) {
            FldTreasureTexIdAdd(chunk);
            TexEntryLoad(chunk);
        }
        if (chunk->tag == TEX_CHUNK_PACKED) {
            unpacked = memAlloc(chunk->id);
            sysLzExpand(unpacked, chunk + 1);
            FldTreasureTexIdAdd(unpacked);
            TexEntryLoad(unpacked);
            memFree(unpacked);
        }
        data = data + chunk->size + 8;
    }
    MdlPoolSelect(&gFldTreasurePool);
    gFldTreasureTexList = TexListCreate(&gFldTreasureTexIds);
}

/* one step of loading the textures and the models; 1 when all is there */
s32 FldTreasureLoadStep(void) {
    s32 read;
    s32 sectors;
    u8 *data;

    switch (gFldTreasureLoadStep) {
    case 0:
        gFldTreasureChunks = gFieldWorkBuffer;
        gFldTreasureReads.textures = FieldReadStart(TREASURE_PARTITION, TREASURE_FILE_TEX, FieldHeapAlloc);
        gFldTreasureReads.models = FieldReadStart(TREASURE_PARTITION, TREASURE_FILE_MODELS, FldTreasureBufferGet);
        gFldTreasureLoadStep++;
        break;
    case 1:
        read = gFldTreasureReads.textures;
        if (FieldReadState(read) != FIELD_READ_DONE) {
            break;
        }
        sectors = FieldReadSectors(read);
        if (sectors != 0) {
            data = FieldReadData(read);
            FldTreasureTexLoad(data, sectors << 11);
            FieldHeapFree(data);
        }
        FieldReadFree(read);
        gFldTreasureLoadStep++;
    case 2:
        read = gFldTreasureReads.models;
        if (FieldReadState(read) != FIELD_READ_DONE) {
            break;
        }
        sectors = FieldReadSectors(read);
        if (sectors != 0) {
            FldTreasureModelsLoad(FieldReadData(read), sectors << 11);
        }
        FieldReadFree(read);
        gFldTreasureLoadStep = 0;
        return 1;
    }
    return 0;
}

/* Adds the models of a file to the pool, each with its place in the file as its
 * id. The outer loop's counter is also the inner one's. */
void FldTreasureModelsLoad(void *data, s32 size) {
    PoolModel *model;
    s32 chunk;
    s32 id;
    NJS_OBJECT *tree;
    u32 i;
    u32 j;

    gFldTreasureChunks = gFieldWorkBuffer;
    chunk = 0;
    id = 0;
    FileChunkParse(data, size, gFldTreasureChunks);
    MdlPoolSelect(&gFldTreasurePool);
    for (i = 0; (s32) i < gFldTreasureChunks->count; i++) {
        if (gFldTreasureChunks->entries[chunk].id == FILE_CHUNK_DMMY) {
            chunk++;
            id++;
        }
        if (gFldTreasureChunks->entries[chunk].id == FILE_CHUNK_GIXL) {
            gFldTreasureChunkTexIds = (TexIds *) gFldTreasureChunks->entries[chunk].data;
            chunk++;
        }
        if (gFldTreasureChunks->entries[chunk].id == FILE_CHUNK_NJCM) {
            tree = (NJS_OBJECT *) gFldTreasureChunks->entries[chunk].data;
            if (gFldTreasureChunkTexIds != NULL) {
                /* counts with the outer loop's i, so that loop ends early or goes back;
                 * it looks unintended */
                for (i = 0; i < gFldTreasureChunkTexIds->count; i++) {
                    for (j = 0; j < gFldTreasureTexIds.count; j++) {
                        if (gFldTreasureChunkTexIds->ids[i] == gFldTreasureTexIds.ids[j]) {
                            gFldTreasureTexRemap->ids[i] = j;
                            break;
                        }
                    }
                }
                gFldTreasureTexRemap->count = gFldTreasureChunkTexIds->count;
                ChrModelRemapTextureIds(tree, gFldTreasureTexRemap);
            }
            gFldTreasureChunkTexIds = NULL;
            model = FldTreasureModelAdd(tree, gFldTreasureTexList);
            model->id = id;
            id++;
            model->motions = NULL;
            model->motions2 = NULL;
            chunk++;
        }
        if (gFldTreasureChunks->entries[chunk].id == FILE_CHUNK_MCS) {
            if (*(s16 *) gFldTreasureChunks->entries[chunk].data == 0) {
                model->parts = NULL;
            } else {
                model->parts = (ModelPartOptions *) gFldTreasureChunks->entries[chunk].data;
            }
            chunk++;
        }
    }
}

PoolModel *FldTreasureModelAdd(NJS_OBJECT *tree, TexList *textures) {
    MdlPoolSelect(&gFldTreasurePool);
    return MdlPoolAddModel(tree, textures);
}

PoolModel *FldTreasureModelFindById(s32 id) {
    s32 i = 0;
    PoolModel *model;

    MdlPoolSelect(&gFldTreasurePool);
    while ((model = MdlPoolGetModel(i)) != NULL) {
        i++;
        if (model->id == id) {
            return model;
        }
    }
    return NULL;
}
