#include "common.h"
#include "slots.h"

extern void *PartyGetMemberById(s32);
extern void MdlPoolSelect(void *);
extern s32 MdlPoolResetData();
extern s32 TexChunksLoad(s32, s32);
extern s32 TexListCreate(s32);
extern s32 gFieldPartyExtraModelPool;
extern s32 gFldModelPool;
extern s32 gFieldPartyExtraTexData;
extern s32 gFieldPartyExtraTexSize;

typedef struct {
    u8 pad0[8];
    void *model;
} Placed;

extern Placed *MdlPoolGetModel(s32);

void FldObjLoadTextures(void) {
    s32 i;
    Placed *placed;

    MdlPoolSelect(&gFldModelPool);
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

void FldObjReleaseTextures(void) {
    s32 i;
    Item *item;

    MdlPoolSelect(&gFldModelPool);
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

void FldObjFreeTextures(void) {
    s32 i;
    Entry *item;

    MdlPoolSelect(&gFldModelPool);
    for (i = 0; (item = (Entry *) MdlPoolGetModel(i)) != 0; i++) {
        if (item->data != 0) {
            (*(void (**)(void *)) njReleaseTextureSlot)(item->data);
            item->used = 0;
        }
    }
}
