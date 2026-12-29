/*
 * Character models in the pool: copying a model tree, cloning a character's
 * model, finding nodes, and the pool's remaining allocators.
 */

#include "common.h"
#include "field_mdlpool.h"
#include "ninja.h"

#define NODE_NO_SCALE 4
#define fabsf __builtin_fabsf

/* FieldNode of field_node.h; the order of the stores needs these types */
typedef struct FieldNode {
    u16 flags;
    u16 pad2;
    u32 state;
    void *model;
    f32 pos[3];
    s32 angle[3];
    f32 scale[3];
    struct FieldNode *child;
    struct FieldNode *next;
    u16 command;
    u16 pad3A;
    f32 scrollU;
    u8 *scrollV;
} FieldNode;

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

/* score 265 - near miss, registers or instruction order differ */
typedef struct Node {
    s32 unk0;
    s32 unk4;
    void *unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    struct Node *child;
    struct Node *sibling;
    u16 unk38;
} Node;

typedef struct {
    s32 data[32];
} S209C98Block;

typedef struct {
    u8 pad0[0x2C];
    void *tree;
    s16 count;
} S209C98;

typedef struct ModelNode2 {
    u8 pad0[0x30];
    struct ModelNode2 *child;
    struct ModelNode2 *next;
} ModelNode2;

typedef struct {
    u8 pad0[0x2C];
    ModelNode2 *root;
} Model;

extern FieldNode *MdlPoolAllocPart(void);
extern ChrModel *MdlPoolAllocModel(void);
extern s32 ChrModelCountParts(void *);
extern ModelNode2 *gModelNodeStack[];
struct ModelNode;

ModelNode2 *ModelNodeByIndex(Model *model, s32 index);
u32 MdlPoolAllocWords(s32 count);

void MdlPoolResetData(void) {
    gMdlPool->tex.top = gMdlPool->tex.start;
}

void MdlPoolReset(void) {
    MdlPool *pool = gMdlPool;

    pool->chrs->count = 0;
    pool->wordTop = pool->wordStart;
    pool->nodes->count = 0;
}

/* copies a model tree into nodes of the map's list */
FieldNode *ModelTreeCopy(NJS_OBJECT *src) {
    FieldNode *head;
    FieldNode *node;
    s32 kind;
    f32 x;
    f32 y;
    f32 z;

    head = MdlPoolAllocPart();
    node = head;
    for (;; src = src->sibling, node->next = MdlPoolAllocPart(), node = node->next) {
        node->flags = 1;
        node->pad2 = 0;
        node->state = src->evalflags;
        node->model = src->model;
        node->pos[0] = src->pos.x;
        node->pos[1] = src->pos.y;
        node->pos[2] = src->pos.z;
        node->angle[0] = src->ang[0];
        node->angle[1] = src->ang[1];
        node->angle[2] = src->ang[2];
        node->scale[0] = src->scl.x;
        node->scale[1] = src->scl.y;
        node->scale[2] = src->scl.z;
        node->scrollU = 0.0f;
        node->scrollV = NULL;
        node->child = NULL;
        node->next = NULL;
        node->command = 0;
        node->pad3A = 0;
        kind = 0;
        if ((node->angle[0] & 0xFFFF) < 16) {
            kind = 1;
        }
        if ((node->angle[1] & 0xFFFF) < 16) {
            kind++;
        }
        if ((node->angle[2] & 0xFFFF) < 16) {
            kind++;
        }
        if (kind == 3) {
            node->state |= NODE_NO_SCALE;
        }
        x = node->scale[0];
        y = node->scale[1];
        z = node->scale[2];
        kind = 0;
        if (fabsf(x - 1.0f) < 0.01f) {
            x = 1.0f;
            kind = 1;
        }
        if (fabsf(y - 1.0f) < 0.01f) {
            y = 1.0f;
            kind++;
        }
        if (fabsf(z - 1.0f) < 0.01f) {
            kind++;
        }
        if (kind == 3) {
            node->state |= NODE_NO_SCALE;
        } else {
            node->state &= ~NODE_NO_SCALE;
        }
        if (x == y) {
            node->command &= 0xFFFE;
        } else {
            node->command |= 1;
        }
        if (src->child != NULL) {
            node->child = ModelTreeCopy(src->child);
        }
        if (src->sibling == NULL) {
            break;
        }
    }
    return head;
}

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

Node *ChrModelCloneParts(Node *source) {
    Node *first = MdlPoolAllocPart();
    Node *node = first;
    for (;;) {
        node->unk4 = source->unk4;
        node->unkC = source->unkC;
        node->unk10 = source->unk10;
        node->unk14 = source->unk14;
        node->unk18 = source->unk18;
        node->unk1C = source->unk1C;
        node->unk20 = source->unk20;
        node->unk24 = source->unk24;
        node->unk28 = source->unk28;
        node->unk2C = source->unk2C;
        node->child = 0;
        node->sibling = 0;
        node->unk38 = source->unk38;
        node->unk8 = source->unk8;
        if (source->child != 0) {
            node->child = ChrModelCloneParts(source->child);
        }
        if (source->sibling == 0) {
            break;
        }
        source = source->sibling;
        node->sibling = MdlPoolAllocPart();
        node = node->sibling;
    }
    return first;
}

S209C98 *ChrModelClone(S209C98 *src) {
    S209C98 *obj = MdlPoolAllocModel();
    void *tree = ChrModelCloneParts(src->tree);
    s32 unused[4];

    *(S209C98Block *)obj = *(S209C98Block *)src;
    obj->tree = tree;
    obj->count = ChrModelCountParts(tree);
    return obj;
}

/* the node at `index` of the tree, counted depth first */
ModelNode2 *ModelNodeByIndex(Model *model, s32 index) {
    ModelNode2 *node = model->root;
    s32 i = 0;
    s32 depth = 0;

    do { /* matching quirk */
        if (index == 0xFF) {
            return NULL;
        }
        while (1) {
            if (i == index) {
                return node;
            }
            if (node->child != NULL) {
                depth++;
                depth--; /* matching quirk */
                gModelNodeStack[depth++] = node;
                node = node->child;
                i++;
            } else {
                while (node->next == NULL && depth > 0) {
                    node = gModelNodeStack[--depth];
                }
                if (node->next == NULL) {
                    return NULL;
                }
                node = node->next;
                i++;
            }
        }
    } while (0);
}

u32 MdlPoolAllocWords(s32 count) {
    MdlPool *pool = gMdlPool;
    u32 block = (u32) pool->wordTop;
    u32 next = block + count * 4;

    if ((u32) pool->wordEnd < next) {
        return 0;
    }
    pool->wordTop = (u8 *) next;
    return block;
}

u32 *MdlPoolAllocQwords(s32 count) {
    MdlPool *pool;
    u32 *block;
    u32 next;
    s32 words;
    s32 i;

    count++;
    pool = gMdlPool;
    words = count * 4;
    block = (u32 *) pool->qwordTop;
    next = (u32) block + count * 16;
    pool->qwordTop = (u8 *) next;
    if (next >= (u32) pool->qwordEnd) {
        return NULL;
    }
    for (i = 0; i < words; i++) {
        block[i] = 0;
    }
    return block;
}

/* takes the pool's next model for the given data and texture list */
PoolModel *MdlPoolAddModel(void *data, s32 textures) {
    PoolModelList *list = gMdlPool->models;
    s32 n = list->count;

    list->count++;
    list->models[n].parts = NULL;
    list->models[n].data = data;
    list->models[n].textures = textures;
    list->models[n].motion = NULL;
    list->models[n].unk10 = NULL;
    return &list->models[n];
}

void *MdlPoolGetModel(s32 index) {
    PoolModelList *list;

    if (index < 0 || (list = gMdlPool->models, index >= list->count)) {
        return NULL;
    }
    return &list->models[index];
}

u32 MdlPoolAllocTexSlots(s32 count) {
    PoolArena *arena = &gMdlPool->tex;
    u32 block = (u32) arena->top;
    u32 next = block + count * 12;

    if (next >= (u32) arena->end) {
        return 0;
    }
    arena->top = (u8 *) next;
    return block;
}

u32 MdlPoolAllocTexSet(void) {
    PoolArena *arena = &gMdlPool->tex;
    u32 block = (u32) arena->top;
    u32 next = block + 8;

    if (next >= (u32) arena->end) {
        return 0;
    }
    arena->top = (u8 *) next;
    return block;
}
