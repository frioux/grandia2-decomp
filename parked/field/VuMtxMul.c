/* score 85 - which copy of the entry's address each store uses */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    void *unk10;
    f32 unk14;
    s32 unk18;
} ModelObject;

typedef struct {
    s32 count;
    ModelObject entries[1];
} ModelObjectList;

typedef struct {
    u8 pad0[0x18];
    ModelObjectList *list;
} ModelPool;

extern ModelPool *gMdlPool;

ModelObject *MdlPoolAddModel(s32 model, s32 texture) {
    ModelObjectList *list = gMdlPool->list;
    s32 n = list->count;

    list->count = n + 1;
    list->entries[n].unk8 = texture;
    list->entries[n].unkC = 0;
    list->entries[n].unk14 = 0;
    list->entries[n].unk4 = model;
    list->entries[n].unk10 = 0;
    return &list->entries[n];
}
