/*
 * Models attached to a part of another model, such as what a character holds:
 * the matrices of those parts, worked out once a frame for the attached models
 * to be drawn from.
 */

#include "common.h"
#include "field_parts.h"
#include "field_model.h"
#include "field_msg.h"
#include "slots.h"

#define PART_TEX_ENTRIES 20

typedef struct {
    s32 count;
    PartTex entries[PART_TEX_ENTRIES];
} PartTexTable;

extern PartTexTable *gPartTexTable;
extern s8 gModelMotionInterp;
extern s32 *gModelMotionData;
extern s32 gModelMotionType;
extern s8 gModelMotionElements;

extern void MtxLoad(f32 *matrix);
extern s32 FieldNodeGetMatrix(FieldNode *node, FieldNode *target, f32 *matrix);
extern s32 FieldNodeGetMotionMatrix(FieldNode *node, FieldNode *target, f32 *matrix);

void PartTexInit(void);
void PartTexUpdate(PartTex *entry);

#define VEC_SUFFIX PartTex
#include "field_vec_funcs.h"

#define OBJ_SUFFIX PartTex
#include "field_obj_funcs.h"

/* Takes the table from the memory at `memory` and returns where the rest starts. */
void *PartTexAlloc(u32 memory) {
    PartTexTable *table;

    memory = (memory & 0x1F) ? (memory & ~0x1F) + 0x20 : memory;
    table = (PartTexTable *) memory;
    gPartTexTable = table;
    memory += sizeof(PartTexTable);
    table->count = PART_TEX_ENTRIES;
    PartTexInit();
    return (void *) memory;
}

void PartTexInit(void) {
    PartTex *entry = gPartTexTable->entries;
    s32 i;

    for (i = 0; i < PART_TEX_ENTRIES; i++, entry++) {
        entry->uses = 0;
        entry->owner = NULL;
        entry->part = NULL;
        njUnitMatrix(entry->matrix);
    }
    gPartTexTable->count = PART_TEX_ENTRIES;
}

PartTex *PartTexFindFree(void) {
    PartTexTable *table = gPartTexTable;
    s32 count = table->count;
    s32 i;

    for (i = 0; i < count; i++) {
        PartTex *entry = &table->entries[i];

        if (entry->uses == 0) {
            return entry;
        }
    }
    return NULL;
}

/* the entry of a part that has models attached already */
PartTex *PartTexFind(FieldNode *part) {
    PartTexTable *table = gPartTexTable;
    s32 count = table->count;
    s32 i;

    for (i = 0; i < count; i++) {
        PartTex *entry = &table->entries[i];

        if (entry->uses && entry->part == part) {
            return entry;
        }
    }
    return NULL;
}

void PartTexRelease(PartTex *released) {
    PartTexTable *table = gPartTexTable;
    s32 count = table->count;
    s32 i;

    for (i = 0; i < count; i++) {
        PartTex *entry = &table->entries[i];

        if (released == entry) {
            entry->part = NULL;
            entry->uses = 0;
            return;
        }
    }
}

/* attaches a model to a part of the owner's */
void PartTexAttach(ChrModel *owner, s32 id, ChrModel *model) {
    PartTex *entry;
    FieldNode *part = ChrModelFindPart(owner, id);

    if (part != NULL) {
        entry = PartTexFind(part);
        if (entry == NULL) {
            entry = PartTexFindFree();
        }
        entry->owner = owner;
        entry->uses++;
        entry->part = part;
        model->attached = entry->matrix;
        model->attr |= CHR_MODEL_ATTACHED;
    }
}

void PartTexDetach(ChrModel *owner, s32 id, ChrModel *model) {
    PartTex *entry;
    FieldNode *part = ChrModelFindPart(owner, id);

    if (part != NULL) {
        entry = PartTexFind(part);
        if (entry != NULL) {
            entry->uses--;
            model->attached = NULL;
            model->attr &= ~CHR_MODEL_ATTACHED;
            if (entry->uses == 0) {
                PartTexRelease(entry);
            }
        }
    }
}

void PartTexUpdateAll(void) {
    s32 count;
    s32 i;

    njPushMatrixEx();
    count = gPartTexTable->count;
    for (i = 0; i < count; i++) {
        PartTex *entry = &gPartTexTable->entries[i];

        if (entry->uses != 0) {
            PartTexUpdate(entry);
        }
    }
    njPopMatrixEx();
}

/* works out the matrix of a part as its owner now stands */
void PartTexUpdate(PartTex *entry) {
    ChrModel *model;
    ChrMotion *motion;
    s32 place;
    s32 found;

    model = entry->owner;
    place = model->flags;
    if (model->attr & CHR_MODEL_ATTACHED) {
        MtxLoad(model->attached);
    }
    njPushMatrixEx();
    place = ~place;
    if (place & FIELD_NODE_NO_TRANSLATE) {
        MtxTranslateVec(model->pos);
    }
    if (place & FIELD_NODE_NO_ROTATE) {
        MtxRotateVec(model->ang);
    }
    if (place & FIELD_NODE_NO_SCALE) {
        MtxScaleV(model->scl);
    }
    found = 0;
    if (model->attr & CHR_MODEL_MOTION) {
        motion = ChrModelGetMotion(model, model->motion);
        found = motion != NULL;
    }
    if (!found) {
        FieldNodeGetMatrix(model->root, entry->part, entry->matrix);
    } else {
        gModelMotionInterp = (motion->u.info >> 6) & 3;
        gModelMotionData = motion->data;
        gModelMotionType = motion->type;
        gModelMotionElements = motion->u.elements & 0xF;
        njSetCnkMotion(motion, model->frame);
        FieldNodeGetMotionMatrix(model->root, entry->part, entry->matrix);
    }
    njPopMatrixEx();
}
