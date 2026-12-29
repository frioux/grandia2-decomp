/* score 390 - register allocation around the part table (the code and offsets match) */
#include "common.h"
#include "slots.h"

typedef struct  {
    u32 tag;
    void *data;
    s32 unk8;
} S20BCE8Chunk;
typedef struct  {
    s32 count;
    S20BCE8Chunk chunks[1];
} S20BCE8File;
typedef struct  {
    s32 id;
    void *model;
    void *unk8;
    void *unkC;
} S20BCE8Part;
typedef struct  {
    u8 pad0[0xC];
    S20BCE8Part *parts;
    void *unk10;
    s16 *motion;
    void *texture;
} S20BCE8Object;
typedef struct  {
    u8 pad0[0x1C];
} S248584;
typedef struct  {
    u8 pad0[0x48];
} S239F20;
extern S248584 D_00248584[];
extern S239F20 gFieldPartyModelPools[];
extern S20BCE8File *gFieldPartyChunks;
extern s32 FieldAfsOpenRetry(s32, s32);
extern void FieldAfsReadStart(s32, s32, void *);
extern s32 FieldAfsGetState(s32);
extern void *FieldArenaAlloc32(S248584 *, s32);
extern void MdlPoolSelect(S239F20 *);
extern void FileChunkParse(void *, s32, S20BCE8File *);
extern u32 *MdlPoolAllocQwords(s32);
extern S20BCE8Object *MdlPoolAddModel(void *, s32);
extern s32 TexListCreate(void *);

S20BCE8Object *FieldPartyModelDataLoad(s32 noTexture, s32 unused, s32 index) {
    s32 file;
    s32 sectors;
    void *buffer;
    S20BCE8Chunk *chunk;
    S20BCE8Chunk *end;
    S20BCE8Chunk *next;
    S20BCE8Object *object;
    S20BCE8Part *part;
    S20BCE8Part *parts;
    void *texture;
    s32 handle;
    s32 i;
    file = FieldAfsOpenRetry(0x82, 2);
    sectors = (*((s32 (**)(s32)) afsGetSectorsSlot))(file);
    buffer = FieldArenaAlloc32(&D_00248584[index], sectors << 11);
    FieldAfsReadStart(file, sectors, buffer);
    while (FieldAfsGetState(file) != 3) {
    }
    (*((void (**)(s32)) afsCloseSlot))(file);
    file = 0;
    MdlPoolSelect(&gFieldPartyModelPools[index]);
    FileChunkParse(buffer, sectors << 11, gFieldPartyChunks);
    handle = 0;
    next = gFieldPartyChunks->chunks;
    end = next + gFieldPartyChunks->count;
    chunk = next++;
    while (chunk < end) {
        if (chunk->tag == 0x4C584947) {
            texture = chunk->data;
            if (noTexture == 0) {
                handle = TexListCreate(texture);
            }
            chunk = next++;
        }
        if (chunk->tag == 0x4D434A4E) {
            object = MdlPoolAddModel(chunk->data, handle);
            object->texture = texture;
            object->parts = (S20BCE8Part *) MdlPoolAllocQwords(0x20);
            object->unk10 = MdlPoolAllocQwords(0x20);
            handle = 0;
            chunk = next++;
        }
        if (chunk->tag == 0x5F53434D) {
            s16 *motion = chunk->data;
            if ((*motion) == 0) {
                object->motion = 0;
            } else {
                object->motion = motion;
            }
            chunk = next++;
        }
        if (chunk->tag == 0x4D444D4E) {
            parts = object->parts;
            part = parts;
            part += file;
            part->id = file + 1;
            part->model = chunk->data;
            chunk = next++;
            if (chunk->tag == 0x4D53534E) {
                part->unk8 = chunk->data;
                chunk = next++;
            }
            if (chunk->tag == 0x544D4147) {
                part->unkC = chunk->data;
                chunk = next++;
            }
            part++;
            file++;
            part->id = 0;
            part->model = 0;
            part->unk8 = 0;
        }
    }
    parts = object->parts;
    for (i = file; i < 16; i++) {
        parts[i].id = 0xFF;
        parts[i].model = 0;
        parts[i].unk8 = 0;
        parts[i].unkC = 0;
    }
    part = parts + 16;
    part->id = 0;
    part->model = 0;
    part->unk8 = 0;
    part->unkC = 0;
    return object;
}
