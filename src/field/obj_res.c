/*
 * Treasure models: the pool they are loaded into and the loader.
 */

#include "common.h"
#include "field_parts.h"
#include "field_mdlpool.h"
#include "field_msg.h"
#include "slots.h"

typedef struct  {
    u32 magic;
    s32 size;
    s32 value;
} S20E758Chunk;

typedef struct  {
    u8 pad0[8];
    s32 buffer;
} S20E758Tex;

typedef struct {
    s32 count;
    s32 ids[1];
} TreasureTexIds;

typedef struct  {
    s32 first;
    s32 second;
} S248F60;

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

extern s32 FieldStaticAlloc32(s32);
extern s32 gFldTreasureBuffer;
extern s32 gFldTreasureBufferEnd;
extern MdlPool gFldTreasurePool;
extern s32 MdlPoolSelect(MdlPool *); /* returns nothing used */
extern s32 MdlPoolLayout();
extern S20EA40Ids *gFldTreasureTexRemap;
extern TreasureTexIds gFldTreasureTexIds;
extern s32 gFldTreasureTexList;
extern s32 TexEntryLoad(void *);
extern s32 TexListCreate(void *);
extern u32 gFldTreasureLoadStep;
extern S20EA40File *gFieldWorkBuffer;
extern S20EA40File *gFldTreasureChunks;
extern S248F60 gFldTreasureReads;
extern u8 FieldReadStart(s32, s32, void *);
extern s32 FieldReadState(s32);
extern s32 FieldReadSectors(s32);
extern u8 *FieldReadData(s32);
extern s32 FieldReadFree(s32);
extern void *FieldHeapAlloc(s32);
extern void FieldHeapFree(void *);
extern S20EA40Ids *gFldTreasureChunkTexIds;
extern void FileChunkParse(void *, s32, void *);
extern void ChrModelRemapTextureIds(void *, S20EA40Ids *);
extern s32 MdlPoolAddModel(s32, s32);
extern s32 *MdlPoolGetModel(s32);

void FldTreasureModelsLoad(void *data, s32 size);
s32 FldTreasureModelAdd(s32 arg0, s32 arg1);

s32 ObjResTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirObjRes(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirObjRes(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirObjRes(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirObjRes(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirObjRes(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirObjRes(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointObjRes(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointObjRes(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWObjRes(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleObjRes(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidObjRes(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddObjRes(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubObjRes(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulObjRes(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3ObjRes(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyObjRes(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterObjRes(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeObjRes(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossObjRes(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotObjRes(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisObjRes(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

void FldTreasureBufferAlloc(void) {
    s32 temp_v0;
    temp_v0 = FieldStaticAlloc32(0x60000);
    gFldTreasureBuffer = temp_v0;
    gFldTreasureBufferEnd = temp_v0 + 0x60000;
}

s32 FldTreasurePoolInit(s32 base) {
    MdlPoolSelect(&gFldTreasurePool);
    gFldTreasurePool.modelCapacity = 0x46;
    gFldTreasurePool.chrCapacity = 0x80;
    gFldTreasurePool.nodeCapacity = 0x100;
    gFldTreasurePool.wordCapacity = 0x190;
    gFldTreasurePool.qwordCapacity = 0x50;
    gFldTreasurePool.texSlotCapacity = 0x64;
    return MdlPoolLayout(base, base + 0xC000);
}

void FldTreasureModelInit(void) {
    s32 temp_v0;

    FldTreasureBufferAlloc();
    temp_v0 = FieldStaticAlloc32(0x10000);
    FldTreasurePoolInit(temp_v0);
    gFldTreasureTexRemap = (S20EA40Ids *) (temp_v0 + 0xFF00);
}

s32 FldTreasureBufferGet(void) {
    return gFldTreasureBuffer;
}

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
    MdlPoolSelect(&gFldTreasurePool);
    gFldTreasureTexList = TexListCreate(&gFldTreasureTexIds);
}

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
                        if (gFldTreasureChunkTexIds->ids[i] == gFldTreasureTexIds.ids[j]) {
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

s32 FldTreasureModelAdd(s32 arg0, s32 arg1) {
    MdlPoolSelect(&gFldTreasurePool);
    return MdlPoolAddModel(arg0, arg1);
}

s32 *FldTreasureModelFindById(s32 id) {
    s32 i = 0;
    s32 *item;

    MdlPoolSelect(&gFldTreasurePool);
    while ((item = MdlPoolGetModel(i)) != 0) {
        i++;
        if (*item == id) {
            return item;
        }
    }
    return 0;
}
