#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x30];
} ModelPool;
typedef struct {
    s32 magic;
    void *data;
    s32 pad;
} Chunk;
typedef struct {
    s32 count;
    Chunk chunks[1];
} ChunkList;
typedef struct {
    s32 id;
    void *data;
    s32 unk8;
    s32 unkC;
} MotionSlot;
typedef struct {
    u8 pad0[8];
    s32 flags;
    MotionSlot *motions;
    void *unk10;
    s16 *unk14;
    void *textures;
    u8 pad1C[0x38];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    f32 unk60;
} Model;
typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x2A];
} Member;
typedef struct {
    s32 textures;
    s32 model;
} FileIds;

extern ChunkList *gFieldWorkBuffer;
extern ChunkList *gFieldPartyChunks;
extern ModelPool gFieldPartyExtraModelPools[2];
extern FileIds gFieldPartyExtraFileIds[2];
extern s32 gFieldDataDir;
extern Member D_00248698[2];
extern void *gFieldPartyExtraTexDataList[2];
extern s32 gFieldPartyExtraTexSizes[2];
extern s32 MdlPoolSelect(ModelPool *);
extern void *FieldStaticAlloc32(s32);
extern s32 MdlPoolLayout(void *, void *);
extern s32 FieldGdFsOpen(s32, s32);
extern s32 FieldGdFsRead(s32, s32, void *);
extern s32 TexChunksLoadFree(void *, s32);
extern void *FieldHeapAlloc(s32);
extern s32 FileChunkParse(void *, s32, ChunkList *);
extern s32 TexListCreate(void *, s32);
extern Model *MdlPoolAddModel(void *, s32);
extern void *MdlPoolAllocQwords(s32);
extern Model *ChrModelCreate(Model *);
extern s32 PartyMemberInit(Member *, Model *);

void FieldPartyExtraModelsLoad(void) {
    s32 i;
    s32 j;
    s32 motion;
    s32 file;
    s32 sectors;
    s32 size;
    u8 *data;
    Model *model;
    Model *done;
    MotionSlot *slot;
    s32 texture;
    void *textures;
    void *heap;
    ModelPool *pool;
    Member *member;
    Chunk *chunk;

    gFieldPartyChunks = gFieldWorkBuffer;
    for (i = 0; i < 2; i++) {
        pool = &gFieldPartyExtraModelPools[i];
        MdlPoolSelect(pool);
        pool->unk0 = 2;
        pool->unk4 = 4;
        pool->unk8 = 50;
        pool->unkC = 50;
        pool->unk10 = 0x44;
        pool->unk14 = 5;
        heap = FieldStaticAlloc32(0x2000);
        MdlPoolLayout(heap, (u8 *) heap + 0x2000);
        if (i == 1) {
            file = FieldGdFsOpen(gFieldPartyExtraFileIds[1].textures, gFieldDataDir);
            gdFsGetFileSctSize(file, &sectors);
            (*(s32(**)(s32, s32 *)) gdFsGetFileSizeSlot)(file, &size);
            gFieldPartyExtraTexDataList[1] = data = FieldStaticAlloc32(sectors * 2048);
            gFieldPartyExtraTexSizes[1] = size;
            while (FieldGdFsRead(file, sectors, data) != 0) {
            }
            gdFsClose(file);
            TexChunksLoadFree(data, size);
        }
        file = FieldGdFsOpen(gFieldPartyExtraFileIds[i].model, gFieldDataDir);
        gdFsGetFileSctSize(file, &sectors);
        (*(s32(**)(s32, s32 *)) gdFsGetFileSizeSlot)(file, &size);
        data = FieldHeapAlloc(sectors * 2048);
        while (FieldGdFsRead(file, sectors, data) != 0) {
        }
        gdFsClose(file);
        FileChunkParse(data, size, gFieldPartyChunks);
        motion = 0;
        texture = 0;
        textures = NULL;
        j = 0;
        while (j < gFieldPartyChunks->count) {
            chunk = &gFieldPartyChunks->chunks[j];
            if (chunk->magic == 0x4C584947) {
                textures = chunk->data;
                if (i == 1) {
                    texture = TexListCreate(textures, 1);
                }
                j++;
            } else if (chunk->magic == 0x4D434A4E) {
                model = MdlPoolAddModel(chunk->data, texture);
                if (i == 0) {
                    model->flags = 0;
                }
                model->textures = textures;
                model->motions = MdlPoolAllocQwords(0x20);
                model->unk10 = MdlPoolAllocQwords(0x20);
                texture = 0;
                j++;
            } else {
                if (chunk->magic == 0x5F53434D) {
                    if (*(s16 *) chunk->data == 0) {
                        model->unk14 = NULL;
                    } else {
                        model->unk14 = chunk->data;
                    }
                    j++;
                }
                if (chunk->magic == 0x4D444D4E) {
                    model->motions[motion].id = motion + 1;
                    model->motions[motion].data = chunk->data;
                    motion++;
                    model->motions[motion].id = 0;
                    model->motions[motion].data = NULL;
                    j++;
                }
            }
        }
        for (j = motion; j < 16; j++) {
            slot = &model->motions[j];
            slot->id = 0xFF;
            slot->data = NULL;
            slot->unk8 = 0;
            slot->unkC = 0;
        }
        slot = &model->motions[16];
        slot->id = 0;
        slot->data = NULL;
        slot->unk8 = 0;
        slot->unkC = 0;
        done = ChrModelCreate(model);
        member = &D_00248698[i];
        PartyMemberInit(member, done);
        done->unk54 = 0;
        done->unk58 = 0;
        done->unk5C = 0;
        done->unk60 = 180.0f;
        member->flags &= ~6;
    }
}
