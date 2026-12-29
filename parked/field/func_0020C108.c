/* score 1420 - field model loading, order of the early setup stores and table addressing */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x30];
} S20C108Anim;
typedef struct  {
    u32 magic;
    void *data;
    s32 pad;
} S20C108Chunk;
typedef struct  {
    s32 count;
    S20C108Chunk chunks[1];
} S20C108File;
typedef struct  {
    s32 id;
    void *data;
    s32 unk8;
    s32 unkC;
} S20C108Slot;
typedef struct  {
    u8 pad0[8];
    s32 flags8;
    S20C108Slot *slots;
    void *unk10;
    void *unk14;
    void *unk18;
    u8 pad1C[0x38];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    f32 unk60;
} S20C108Model;
typedef struct  {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x2A];
} S20C108Object;
typedef struct  {
    s32 unk0;
    s32 unk4;
} S20C108Pair;
extern S20C108File *gFieldWorkBuffer;
extern S20C108File *gFieldPartyChunks;
extern S20C108Anim D_0023A118[2];
extern S20C108Pair D_0023A8B0[];
extern s32 D_0023A34C;
extern S20C108Object D_00248698[];
extern s32 D_00248730[];
extern s32 D_00248738[];
extern s32 MdlPoolSelect(S20C108Anim *);
extern void *FieldStaticAlloc32();
extern s32 MdlPoolLayout(void *, void *);
extern s32 FieldGdFsOpen(s32, s32);
extern s32 FieldGdFsRead(s32, s32, void *);
extern s32 TexChunksLoadFree(void *, s32);
extern void *FieldHeapAlloc(s32);
extern s32 FileChunkParse(void *, s32, S20C108File *);
extern s32 TexListCreate(void *, s32);
extern S20C108Model *MdlPoolAddModel(void *, s32);
extern void *MdlPoolAllocQwords(s32);
extern S20C108Model *ChrModelCreate(S20C108Model *);
extern s32 PartyMemberInit(S20C108Object *, S20C108Model *);

void FieldPartyExtraModelsLoad(void) {
    s32 i;
    S20C108Anim *anim;
    void *heap;
    s32 reader;
    s32 sectors;
    s32 size;
    u8 *data;
    u8 *extra;
    S20C108Model *model;
    s32 n;
    s32 slot;
    s32 texture;
    void *lights;
    S20C108Model *finished;
    S20C108Object *object;
    gFieldPartyChunks = gFieldWorkBuffer;
    for (i = 0; i < 2; i++) {
        anim = &D_0023A118[i];
        MdlPoolSelect(anim);
        anim->unk0 = 2;
        anim->unk14 = 5;
        anim->unk4 = 4;
        anim->unkC = 0x32;
        anim->unk10 = 0x44;
        anim->unk8 = 0x32;
        heap = FieldStaticAlloc32(0x2000, anim);
        MdlPoolLayout(heap, ((u8 *) heap) + 0x2000);
        if (i == 1) {
            reader = FieldGdFsOpen(D_0023A8B0[1].unk0, D_0023A34C);
            gdFsGetFileSctSize(reader, &sectors);
            (*((s32 (**)(s32, s32 *)) gdFsGetFileSizeSlot))(reader, &size);
            extra = FieldStaticAlloc32(sectors << 11);
            D_00248730[1] = (s32) extra;
            D_00248738[1] = size;
            while (FieldGdFsRead(reader, sectors, extra) != 0) {
            }
            (*((s32 (**)(s32)) gdFsCloseSlot))(reader);
            TexChunksLoadFree(extra, size);
        }
        reader = FieldGdFsOpen(D_0023A8B0[i].unk4, D_0023A34C);
        gdFsGetFileSctSize(reader, &sectors);
        (*((s32 (**)(s32, s32 *)) gdFsGetFileSizeSlot))(reader, &size);
        data = FieldHeapAlloc(sectors << 11);
        while (FieldGdFsRead(reader, sectors, data) != 0) {
        }
        (*((s32 (**)(s32)) gdFsCloseSlot))(reader);
        slot = 0;
        FileChunkParse(data, size, gFieldPartyChunks);
        texture = 0;
        lights = 0;
        for (n = 0; n < gFieldPartyChunks->count; n++) {
            S20C108Chunk *chunk = &gFieldPartyChunks->chunks[n];
            if (chunk->magic == 0x4C584947) {
                lights = chunk->data;
                if (i == 1) {
                    texture = TexListCreate(lights, 1);
                }
            } else
                if (chunk->magic == 0x4D434A4E) {
                model = MdlPoolAddModel(chunk->data, texture);
                if (i == 0) {
                    model->flags8 = 0;
                }
                model->unk18 = lights;
                model->slots = MdlPoolAllocQwords(0x20);
                model->unk10 = MdlPoolAllocQwords(0x20);
                texture = 0;
            } else {
                do {
                    if (chunk->magic == 0x5F53434D) {
                        if ((*((s16 *) chunk->data)) != 0) {
                            model->unk14 = chunk->data;
                        } else {
                            model->unk14 = 0;
                        }
                    }
                }
                while (0);
                if (chunk->magic == 0x4D444D4E) {
                    model->slots[slot].data = chunk->data;
                    model->slots[slot].id = slot + 1;
                    slot++;
                    model->slots[slot].data = 0;
                    model->slots[slot].id = 0;
                }
            }
        }
        for (n = slot; n < 0x10; n++) {
            model->slots[n].id = 0xFF;
            model->slots[n].unkC = 0;
            model->slots[n].data = 0;
            model->slots[n].unk8 = 0;
        }
        model->slots[16].id = 0;
        model->slots[16].unkC = 0;
        model->slots[16].data = 0;
        model->slots[16].unk8 = 0;
        finished = ChrModelCreate(model);
        object = &D_00248698[i];
        PartyMemberInit(object, finished);
        finished->unk54 = 0;
        finished->unk60 = 180.0f;
        object->flags &= 0xFFF9;
        finished->unk58 = 0;
        finished->unk5C = 0;
    }
}
