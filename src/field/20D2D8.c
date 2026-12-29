#include "common.h"
#include "slots.h"

extern void *PartyGetMemberById(s32);
extern void MdlPoolSelect(void *);
extern s32 MdlPoolResetData();
extern s32 TexChunksLoad(s32, s32);
extern s32 TexListCreate(s32);
extern s32 gFieldPartyExtraModelPool;
extern s32 gFieldMapModelPool;
extern s32 gFieldPartyExtraTexData;
extern s32 gFieldPartyExtraTexSize;

typedef struct {
    u8 pad0[0x24];
    void *unk24;
} S20D2D8_temp_v0;

void FieldPartyExtraTexRelease(void) {
    S20D2D8_temp_v0 *temp_v0;

    temp_v0 = PartyGetMemberById(9);
    njReleaseTexture((*(s32 *)((u8 *)((temp_v0->unk24)) + 0x64)));
    (*(s32 *)((u8 *)((temp_v0->unk24)) + 0x64)) = 0;
}

typedef struct {
    u8 pad0[0x3C];
    void *unk3C;
    u8 pad40[0x24];
    s32 unk64;
} S20D320_temp_s0;

void FieldPartyExtraTexReload(void) {
    s32 temp_v0;
    S20D320_temp_s0 *temp_s0;
    TexChunksLoad(gFieldPartyExtraTexData, gFieldPartyExtraTexSize);
    temp_s0 = *((void **) (((u8 *) PartyGetMemberById(9)) + 0x24));
    MdlPoolSelect(&gFieldPartyExtraModelPool);
    MdlPoolResetData();
    temp_v0 = TexListCreate(*((s32 *) (((u8 *) (temp_s0->unk3C)) + 0x18)));
    *((s32 *) (((u8 *) (temp_s0->unk3C)) + 8)) = temp_v0;
    temp_s0->unk64 = temp_v0;
}

typedef struct {
    u8 pad0[8];
    void *model;
} Placed;

extern Placed *MdlPoolGetModel(s32);

void MapModelLoadTextures(void) {
    s32 i;
    Placed *placed;

    MdlPoolSelect(&gFieldMapModelPool);
    for (i = 0; (placed = MdlPoolGetModel(i)) != NULL; i++) {
        if (placed->model != NULL) {
            (*(void (**)(void *)) njLoadTextureSlot)(placed->model);
        }
    }
}

typedef struct {
    u8 pad0[8];
    void *data;
} Item;

void MapModelReleaseTextures(void) {
    s32 i;
    Item *item;

    MdlPoolSelect(&gFieldMapModelPool);
    for (i = 0; (item = MdlPoolGetModel(i)) != 0; i++) {
        if (item->data != 0) {
            (*(void (**)(void *)) njReleaseTextureSlot)(item->data);
        }
    }
}

typedef struct {
    u8 pad0[4];
    s32 used;
    void *data;
} Entry;

void MapModelFreeTextures(void) {
    s32 i;
    Entry *item;

    MdlPoolSelect(&gFieldMapModelPool);
    for (i = 0; (item = (Entry *) MdlPoolGetModel(i)) != 0; i++) {
        if (item->data != 0) {
            (*(void (**)(void *)) njReleaseTextureSlot)(item->data);
        }
        item->used = 0;
    }
}
