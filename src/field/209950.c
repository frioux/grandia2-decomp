#include "common.h"

typedef struct {
    u16 flags;
    u16 value;
} NodeKey;

typedef struct {
    u16 count;
    NodeKey keys[1];
} NodeKeys;

typedef struct {
    u16 id;
    u16 node;
} ModelPart;
typedef struct {
    ModelPart entries[1];
} ModelPartList;

typedef struct {
    u8 pad0[2];
    u16 unk2;
    u32 flags;
    u8 pad8[0x30];
    u16 unk38;
    u8 pad3A[0xA];
} ModelNode;

typedef struct {
    u8 pad0[4];
    void *source;
    s32 unk8;
    u8 padC[8];
    NodeKeys *keys;
} ModelSource;

typedef struct {
    u16 unk0;
    u16 unk2;
    s32 kind;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    f32 x;
    f32 y;
    f32 z;
    ModelNode *root;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u8 unk36;
    u8 unk37;
    s32 unk38;
    ModelSource *src;
    s32 unk40;
    f32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    ModelPartList *parts;
    s32 unk6C;
} ChrModel;

extern ChrModel *MdlPoolAllocModel(void);
extern ModelNode *ModelTreeCopy(void *);
extern s32 ChrModelCountParts(ModelNode *);
extern ModelPartList *MdlPoolAllocWords(s32);
extern ModelNode *ModelNodeByIndex(ChrModel *, s32);

/* makes a character's model from a loaded one: copies its nodes and lists the ones with ids */
ChrModel *ChrModelCreate(ModelSource *src) {
    ChrModel *obj;
    ModelNode *base;
    ModelNode *node;
    NodeKeys *keys;
    ModelPartList *list;
    s32 used;
    s32 count;
    s32 i;
    s32 n; /* the parts counted, then a node's index */
    u16 flags;
    s32 value;
    s32 unk8;
    s32 unused[4];

    obj = MdlPoolAllocModel();
    unk8 = src->unk8;
    node = ModelTreeCopy(src->source);
    obj->unk0 = 0;
    obj->unk2 = 0;
    obj->kind = 7;
    obj->unk8 = 0;
    obj->unkC = 0;
    obj->unk10 = 0;
    obj->unk14 = 0;
    obj->unk18 = 0;
    obj->unk1C = 0;
    obj->x = 1.0f;
    obj->y = 1.0f;
    obj->z = 1.0f;
    obj->root = node;
    obj->unk30 = ChrModelCountParts(node);
    obj->unk37 = 0;
    obj->unk36 = 0xFF;
    obj->unk64 = unk8;
    obj->unk32 = 0x1400;
    obj->unk34 = 0;
    obj->unk44 = 1.0f;
    obj->unk40 = 0;
    obj->src = src;
    obj->unk48 = 0;
    obj->unk4C = 0;
    obj->unk50 = 0;
    obj->unk54 = 0;
    obj->unk58 = 0;
    obj->unk5C = 0;
    obj->unk60 = 0;
    obj->parts = NULL;
    keys = src->keys;
    if (keys == NULL) {
        return obj;
    }
    count = keys->count;
    n = 0;
    for (i = 0; i < count; i++) {
        flags = keys->keys[i].flags;
        if (flags != 0)
            n++;
    }
    list = NULL;
    if (n > 0) {
        list = MdlPoolAllocWords(n + 1);
        obj->parts = list;
    }
    base = obj->root;
    used = 0;
    for (i = 0; i < count; i++) {
        node = ModelNodeByIndex(obj, i);
        if (node != NULL) {
            n = (u32) ((u8 *) node - (u8 *) base) / sizeof(ModelNode);
            flags = keys->keys[i].flags;
            value = keys->keys[i].value;
            if (value & 1) {
                node->flags |= 8;
            }
            if (value & ~1) {
                value &= ~1;
                node->unk38 |= (value & ~0xFF) | ((value << 1) & 0xFE) | 2;
            }
            node->unk2 = keys->keys[i].flags;
            if (flags != 0 && list != NULL) {
                list->entries[used].id = flags;
                list->entries[used].node = n;
                used++;
            }
        }
    }
    if (list == NULL)
        return obj;
    list->entries[used].id = 0;
    list->entries[used].node = 0;
    return obj;
}
