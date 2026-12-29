/*
 * The map's objects: their models, textures, motions and drawing.
 */

#include "common.h"
#include "field_parts.h"
#include "field_mdlpool.h"
#include "field_msg.h"
#include "slots.h"

/* the map's object models; MAP_ID.INI's numbers are places in this list */
typedef struct {
    s32 count;
    ChrModel *items[0x40];
} FldObjList;

#define DISP_OBJECTS 4 /* in gDebugDispFlags */

extern FldObjList *fldModelTable;
extern MdlPool gFldModelPool;
extern FldObjList gFldObjList;
extern u8 gDebugDispFlags;
extern void ChrMotUpdate(ChrModel *model);
extern void ModelCalcBounds(FieldNode *node, f32 *centre, f32 *radius);

void FldObjFreeTextures(void);
void FldObjSetupNodes(ChrModel *model);

#define VEC_SUFFIX FldObj
#include "field_vec_funcs.h"

/* lays the pool out in the memory, and returns what is left of it */
u32 *FldObjInit(u32 *memory) {
    fldModelTable = &gFldObjList;
    gFldObjList.count = 0;
    MdlPoolSelect(&gFldModelPool);
    gFldModelPool.modelCapacity = 0x40;
    gFldModelPool.chrCapacity = 0x100;
    gFldModelPool.nodeCapacity = 0x800;
    gFldModelPool.wordCapacity = 2000;
    gFldModelPool.qwordCapacity = 2000;
    gFldModelPool.texSlotCapacity = 400;
    return MdlPoolLayout(memory, memory + 0xFA00);
}

void FldObjReset(void) {
    MdlPoolSelect(&gFldModelPool);
    MdlPoolReset();
    gFldObjList.count = 0;
    fldModelTable->count = 0;
}

void FldObjFree(void) {
    MdlPoolSelect(&gFldModelPool);
    FldObjFreeTextures();
    MdlPoolClear();
    gFldObjList.count = 0;
    fldModelTable->count = 0;
}

void FldObjAdd(ChrModel *model) {
    s32 count = fldModelTable->count;

    fldModelTable->items[count] = model;
    fldModelTable->count = count + 1;
    FldObjSetupNodes(model);
}

void FldObjLoadTextures(void) {
    s32 i;
    PoolModel *model;

    MdlPoolSelect(&gFldModelPool);
    for (i = 0; (model = MdlPoolGetModel(i)) != NULL; i++) {
        if (model->textures != NULL) {
            njLoadTexture(model->textures);
        }
    }
}

void FldObjReleaseTextures(void) {
    s32 i;
    PoolModel *model;

    MdlPoolSelect(&gFldModelPool);
    for (i = 0; (model = MdlPoolGetModel(i)) != NULL; i++) {
        if (model->textures != NULL) {
            njReleaseTexture(model->textures);
        }
    }
}

void FldObjFreeTextures(void) {
    s32 i;
    PoolModel *model;

    MdlPoolSelect(&gFldModelPool);
    for (i = 0; (model = MdlPoolGetModel(i)) != NULL; i++) {
        if (model->textures != NULL) {
            njReleaseTexture(model->textures);
            model->tree = NULL; /* the model goes; its textures stay set */
        }
    }
}

ChrModel *FldObjGet(s32 index) {
    if (index < 0) {
        return NULL;
    }
    if (index < fldModelTable->count) {
        return fldModelTable->items[index];
    }
    return NULL;
}

ChrModel *FldObjFindById(s32 id) {
    s32 i;

    for (i = 0; i < fldModelTable->count; i++) {
        ChrModel *model = fldModelTable->items[i];

        if (model->id == id) {
            return model;
        }
    }
    return NULL;
}

void FldObjDrawAll(void) {
    s32 i;
    ChrModel *model;

    if (gDebugDispFlags & DISP_OBJECTS) {
        for (i = 0; i < fldModelTable->count; i++) {
            model = fldModelTable->items[i];
            if (model != NULL) {
                njControl3D(0x40100000);
                ChrModelDraw(model);
                njControl3D(0x40100000);
            }
        }
    }
}

/* forgets how far the objects moved in the last frame */
void FldObjClearAllMoves(void) {
    s32 count = fldModelTable->count;
    s32 i;
    ChrModel *model;

    for (i = 0; i < count; i++) {
        model = fldModelTable->items[i];
        if (model != NULL) {
            f32 *d = model->delta;
            *d++ = 0.0f;
            *d++ = 0.0f;
            *d = 0.0f;
        }
    }
}

void FldObjUpdateMotions(void) {
    s32 i;

    for (i = 0; i < fldModelTable->count; i++) {
        ChrMotUpdate(fldModelTable->items[i]);
    }
}

/* Puts a bounding sphere in front of each group of nodes below the root, so that
 * groups out of sight are not drawn. */
void FldObjSetupNodes(ChrModel *model) {
    FieldNode *root;
    FieldNode *node;
    FieldNode *bounds;
    FieldNode *group;

    if (model != NULL && (root = model->root) != NULL && (node = root->child) != NULL) {
        do {
            if (node->model == NULL && node->child != NULL) {
                bounds = MdlPoolAllocPart();
                ModelCalcBounds(node->child, bounds->pos, (f32 *) &bounds->angle[0]);
                group = node->child;
                node->child = bounds;
                bounds->flags = FIELD_NODE_BOUNDS | 1;
                bounds->part = 0;
                bounds->model = (FieldNodeModel *) group;
            }
            node = node->next;
        } while (node != NULL);
    }
}
