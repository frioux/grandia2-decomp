#include "common.h"
#include "slots.h"

extern s32 FieldStaticAlloc32(s32);
extern s32 FldTreasureBufferAlloc();
extern s32 FldTreasurePoolInit(s32);
extern s32 gFldTreasureTexRemap;
extern s32 gFldTreasureBuffer;

void FldTreasureModelInit(void) {
    s32 temp_v0;

    FldTreasureBufferAlloc();
    temp_v0 = FieldStaticAlloc32(0x10000);
    FldTreasurePoolInit(temp_v0);
    gFldTreasureTexRemap = temp_v0 + 0xFF00;
}

s32 FldTreasureBufferGet(void) {
    return gFldTreasureBuffer;
}

typedef struct  {
    u32 magic;
    s32 size;
    s32 value;
} S20E758Chunk;
typedef struct  {
    u8 pad0[8];
    s32 buffer;
} S20E758Tex;
typedef struct  {
    s32 count;
    s32 ids[1];
} S23A918;
extern S23A918 gFldTreasureTexIds;
extern s32 gFldTreasurePool[];
extern s32 gFldTreasureTexList;
extern s32 TexEntryLoad(void *);
extern void MdlPoolSelect(void *);
extern s32 TexListCreate(void *);

void FldTreasureTexLoad(u8 *data, s32 size) {
    u8 *end = data + size;
    S20E758Chunk *chunk;
    S20E758Tex *tex;
    s32 n;
    gFldTreasureTexIds.count = 0;
    while ((data < end) && ((*((u32 *) data)) != 0)) {
        chunk = (S20E758Chunk *) data;
        if (chunk->magic == 0x58494247) {
            n = gFldTreasureTexIds.count;
            gFldTreasureTexIds.count = n + 1;
            gFldTreasureTexIds.ids[n] = chunk->value;
            TexEntryLoad(chunk);
        }
        if (chunk->magic == 0x4332364C) {
            tex = (*((S20E758Tex *(**)(s32)) memAllocSlot))(chunk->value);
            (*((void (**)(S20E758Tex *, void *)) sysLzExpandSlot))(tex, chunk + 1);
            n = gFldTreasureTexIds.count;
            gFldTreasureTexIds.count = n + 1;
            gFldTreasureTexIds.ids[n] = tex->buffer;
            TexEntryLoad(tex);
            (*((void (**)(S20E758Tex *)) memFreeSlot))(tex);
        }
        data = (data + chunk->size) + 8;
    }
    MdlPoolSelect(gFldTreasurePool);
    gFldTreasureTexList = TexListCreate(&gFldTreasureTexIds);
}

typedef struct  {
    s32 first;
    s32 second;
} S248F60;
extern u32 gFldTreasureLoadStep;
extern s32 gFieldWorkBuffer;
extern s32 gFldTreasureChunks;
extern S248F60 gFldTreasureReads;
extern s32 FieldReadStart(s32, s32, void *);
extern s32 FieldReadState(s32);
extern s32 FieldReadSectors(s32);
extern u8 *FieldReadData(s32);
extern s32 FieldReadFree(s32);
extern void *FieldHeapAlloc(s32);
extern void FieldHeapFree(void *);
extern void FldTreasureTexLoad(u8 *, s32);
extern void FldTreasureModelsLoad(u8 *, s32);

s32 FldTreasureLoadStep(void) {
    s32 handle;
    s32 sectors;
    u8 *data;
    switch (gFldTreasureLoadStep) {
        case 0:
            gFldTreasureChunks = gFieldWorkBuffer;
            gFldTreasureReads.first = FieldReadStart(0x82, 2, FieldHeapAlloc);
            gFldTreasureReads.second = FieldReadStart(0x82, 3, FldTreasureBufferGet);
            gFldTreasureLoadStep++;
            break;
        case 1:
            handle = gFldTreasureReads.first;
            if (FieldReadState(handle) != 2) {
            break;
        }
            sectors = FieldReadSectors(handle);
            if (sectors != 0) {
            data = FieldReadData(handle);
            FldTreasureTexLoad(data, sectors << 11);
            FieldHeapFree(data);
        }
            FieldReadFree(handle);
            gFldTreasureLoadStep++;
        case 2:
            handle = gFldTreasureReads.second;
            if (FieldReadState(handle) != 2) {
            break;
        }
            sectors = FieldReadSectors(handle);
            if (sectors != 0) {
            FldTreasureModelsLoad(FieldReadData(handle), sectors << 11);
        }
            FieldReadFree(handle);
            gFldTreasureLoadStep = 0;
            return 1;
    }
    return 0;
}
