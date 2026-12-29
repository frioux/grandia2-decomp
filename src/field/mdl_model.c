/*
 * Character models in the pool: copying a model tree, cloning a character's
 * model, finding nodes, and the pool's remaining allocators.
 */

#include "common.h"
#include "field_mdlpool.h"
#include "ninja.h"

#define fabsf __builtin_fabsf

extern FieldNode *gModelNodeStack[];

FieldNode *ModelNodeByIndex(ChrModel *model, s32 index);

/* frees the texture lists only */
s32 MdlPoolResetData(void) {
    gMdlPool->tex.top = gMdlPool->tex.start;
}

/* frees the character models, but not the loaded ones nor their motions */
s32 MdlPoolReset(void) {
    MdlPool *pool = gMdlPool;

    pool->chrs->count = 0;
    pool->words.top = pool->words.start;
    pool->nodes->count = 0;
}

/* copies a model tree into nodes of the pool, noting which need no scaling */
FieldNode *ModelTreeCopy(NJS_OBJECT *src) {
    FieldNode *head;
    FieldNode *node;
    s32 same;
    f32 x;
    f32 y;
    f32 z;

    head = MdlPoolAllocPart();
    node = head;
    for (;; src = src->sibling, node->next = MdlPoolAllocPart(), node = node->next) {
        node->flags = 1;
        node->part = 0;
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
        node->scrollV = 0.0f;
        node->child = NULL;
        node->next = NULL;
        node->command = 0;
        node->hidden = 0;
        same = 0;
        if ((node->angle[0] & 0xFFFF) < 16) {
            same = 1;
        }
        if ((node->angle[1] & 0xFFFF) < 16) {
            same++;
        }
        if ((node->angle[2] & 0xFFFF) < 16) {
            same++;
        }
        if (same == 3) { /* unturned: surely meant for NO_ROTATE; decided again below */
            node->state |= FIELD_NODE_NO_SCALE;
        }
        x = node->scale[0];
        y = node->scale[1];
        z = node->scale[2];
        same = 0;
        if (fabsf(x - 1.0f) < 0.01f) {
            x = 1.0f;
            same = 1;
        }
        if (fabsf(y - 1.0f) < 0.01f) {
            y = 1.0f;
            same++;
        }
        if (fabsf(z - 1.0f) < 0.01f) {
            same++;
        }
        if (same == 3) {
            node->state |= FIELD_NODE_NO_SCALE;
        } else {
            node->state &= ~FIELD_NODE_NO_SCALE;
        }
        if (x == y) {
            node->command &= ~1;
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
ChrModel *ChrModelCreate(PoolModel *source) {
    ChrModel *model;
    FieldNode *root;
    FieldNode *node;
    ModelPartOptions *options;
    ChrModelParts *parts;
    TexList *textures;
    s32 used;
    s32 count;
    s32 i;
    s32 n; /* the parts counted, then a node's index */
    u16 part;
    s32 option;
    s32 unused[4];

    model = MdlPoolAllocModel();
    textures = source->textures;
    node = ModelTreeCopy(source->tree);
    model->unk0 = 0;
    model->id = 0;
    model->flags = FIELD_NODE_NO_TRANSLATE | FIELD_NODE_NO_ROTATE | FIELD_NODE_NO_SCALE;
    model->pos[0] = 0.0f;
    model->pos[1] = 0.0f;
    model->pos[2] = 0.0f;
    model->ang[0] = 0;
    model->ang[1] = 0;
    model->ang[2] = 0;
    model->scl[0] = 1.0f;
    model->scl[1] = 1.0f;
    model->scl[2] = 1.0f;
    model->root = node;
    model->partCount = ChrModelCountParts(node);
    model->dim = 0;
    model->alpha = 0xFF;
    model->texList = textures;
    model->attr = CHR_MODEL_PLAYING | CHR_MODEL_MOTION;
    model->blend = 0;
    model->motSpeed = 1.0f;
    model->frame = 0.0f;
    model->source = source;
    model->delta[0] = 0.0f;
    model->delta[1] = 0.0f;
    model->delta[2] = 0.0f;
    model->centre[0] = 0.0f;
    model->centre[1] = 0.0f;
    model->centre[2] = 0.0f;
    model->radius = 0.0f;
    model->parts = NULL;
    options = source->parts;
    if (options == NULL) {
        return model;
    }
    count = options->count;
    n = 0;
    for (i = 0; i < count; i++) {
        part = options->nodes[i].part;
        if (part != 0) {
            n++;
        }
    }
    parts = NULL;
    if (n > 0) {
        parts = MdlPoolAllocWords(n + 1);
        model->parts = parts;
    }
    root = model->root;
    used = 0;
    for (i = 0; i < count; i++) {
        node = ModelNodeByIndex(model, i);
        if (node != NULL) {
            n = (u32) ((u8 *) node - (u8 *) root) / sizeof(FieldNode);
            part = options->nodes[i].part;
            option = options->nodes[i].option;
            if (option & 1) {
                node->state |= FIELD_NODE_NO_DRAW;
            }
            if (option & ~1) {
                option &= ~1;
                node->command |= (option & ~0xFF) | ((option << 1) & 0xFE) | 2;
            }
            node->part = options->nodes[i].part;
            if (part != 0 && parts != NULL) {
                parts->entries[used].id = part;
                parts->entries[used].node = n;
                used++;
            }
        }
    }
    if (parts == NULL) {
        return model;
    }
    parts->entries[used].id = 0;
    parts->entries[used].node = 0;
    return model;
}

FieldNode *ChrModelCloneParts(FieldNode *source) {
    FieldNode *first = MdlPoolAllocPart();
    FieldNode *node = first;

    for (;;) {
        node->state = source->state;
        node->pos[0] = source->pos[0];
        node->pos[1] = source->pos[1];
        node->pos[2] = source->pos[2];
        node->angle[0] = source->angle[0];
        node->angle[1] = source->angle[1];
        node->angle[2] = source->angle[2];
        node->scale[0] = source->scale[0];
        node->scale[1] = source->scale[1];
        node->scale[2] = source->scale[2];
        node->child = NULL;
        node->next = NULL;
        node->command = source->command;
        node->model = source->model;
        if (source->child != NULL) {
            node->child = ChrModelCloneParts(source->child);
        }
        if (source->next == NULL) {
            break;
        }
        source = source->next;
        node->next = MdlPoolAllocPart();
        node = node->next;
    }
    return first;
}

ChrModel *ChrModelClone(ChrModel *source) {
    ChrModel *model = MdlPoolAllocModel();
    FieldNode *root = ChrModelCloneParts(source->root);
    s32 unused[4];

    *model = *source;
    model->root = root;
    model->partCount = ChrModelCountParts(root);
    return model;
}

/* the node at `index` of the tree, counted depth first; 0xFF is none */
FieldNode *ModelNodeByIndex(ChrModel *model, s32 index) {
    FieldNode *node = model->root;
    s32 i = 0;
    s32 depth = 0;

    do { /* matching quirk: it and the next one give i its register; rewriting the loops did not */
        if (index == 0xFF) {
            return NULL;
        }
        for (;;) {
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

/* room for `count` words */
void *MdlPoolAllocWords(s32 count) {
    MdlPool *pool = gMdlPool;
    u32 *block = pool->words.top;
    u32 *next = block + count;

    if (next > pool->words.end) {
        return NULL;
    }
    pool->words.top = next;
    return block;
}

/* room for `count` entries of 16 bytes and the empty one that ends their list */
void *MdlPoolAllocQwords(s32 count) {
    MdlPool *pool;
    u32 *block;
    u32 *next;
    s32 words;
    s32 i;

    count++;
    pool = gMdlPool;
    words = count * 4;
    block = pool->qwords.top;
    next = block + words;
    pool->qwords.top = next;
    if (next >= pool->qwords.end) {
        return NULL;
    }
    for (i = 0; i < words; i++) {
        block[i] = 0;
    }
    return block;
}

/* takes the pool's next model for the given tree and texture list */
PoolModel *MdlPoolAddModel(NJS_OBJECT *tree, TexList *textures) {
    PoolModelList *list = gMdlPool->models;
    s32 n = list->count;

    list->count++;
    list->models[n].motions = NULL;
    list->models[n].tree = tree;
    list->models[n].textures = textures;
    list->models[n].parts = NULL;
    list->models[n].motions2 = NULL;
    return &list->models[n];
}

PoolModel *MdlPoolGetModel(s32 index) {
    PoolModelList *list;

    if (index < 0 || (list = gMdlPool->models, index >= list->count)) {
        return NULL;
    }
    return &list->models[index];
}

TexSlot *MdlPoolAllocTexSlots(s32 count) {
    PoolArena *arena = &gMdlPool->tex;
    TexSlot *slots = (TexSlot *) arena->top;
    TexSlot *next = slots + count;

    if ((u32 *) next >= arena->end) {
        return NULL;
    }
    arena->top = (u32 *) next;
    return slots;
}

TexList *MdlPoolAllocTexSet(void) {
    PoolArena *arena = &gMdlPool->tex;
    TexList *list = (TexList *) arena->top;
    TexList *next = list + 1;

    if ((u32 *) next >= arena->end) {
        return NULL;
    }
    arena->top = (u32 *) next;
    return list;
}
