/* The model pool: one block holding the loaded models, the character models
 * made from them and their nodes. There is one each for the map's objects, its
 * tenants, its treasures and each party member; MdlPoolSelect says which one
 * the other functions mean. */
#ifndef FIELD_MDLPOOL_H
#define FIELD_MDLPOOL_H

#include "common.h"
#include "field_model.h"
#include "field_tex.h"

/* a loaded model */
typedef struct PoolModel {
    s32 id;
    NJS_OBJECT *tree;
    TexList *textures;
    ChrMotionEntry *motions;
    ChrMotionEntry *motions2;   /* those with CHR_MOTION_SECOND in their numbers */
    ModelPartOptions *parts;
    TexIds *texIds;             /* what the texture list was made from */
} PoolModel;

typedef struct {
    s32 count;
    PoolModel models[1];
} PoolModelList;

typedef struct {
    s32 count;
    ChrModel models[1];
} PoolChrList;

typedef struct {
    s32 count;
    FieldNode nodes[1];
} PoolNodeList;

typedef struct {
    u32 *start;
    u32 *top;
    u32 *end;
} PoolArena;

/* The pool: how many of each thing it holds, where each lies in its one block,
 * and how much of each is in use. */
typedef struct {
    s32 modelCapacity;   /* loaded models */
    s32 chrCapacity;     /* character models made from them */
    s32 nodeCapacity;    /* their tree nodes */
    s32 wordCapacity;    /* words, for the lists of parts */
    s32 qwordCapacity;   /* 16 bytes each, for the lists of motions */
    s32 texSlotCapacity; /* 12 bytes each, for the lists of textures */
    PoolModelList *models;
    PoolChrList *chrs;
    PoolNodeList *nodes;
    PoolArena words;
    PoolArena qwords;
    PoolArena tex;
} MdlPool;

extern MdlPool *gMdlPool;

/* shares the memory at `p` among the parts of the pool that is selected and
 * returns where the rest starts; it does not look at the end */
u32 *MdlPoolLayout(u32 *p, u32 *end);
/* these return nothing, for all their type */
s32 MdlPoolResetData(void);
s32 MdlPoolSelect(MdlPool *pool);
s32 MdlPoolReset(void);
s32 MdlPoolClear(void);
PoolModel *MdlPoolAddModel(NJS_OBJECT *tree, TexList *textures);
PoolModel *MdlPoolGetModel(s32 index);
FieldNode *MdlPoolAllocNode(void);
ChrModel *MdlPoolAllocModel(void);
void *MdlPoolAllocWords(s32 count);
void *MdlPoolAllocQwords(s32 count);
TexSlot *MdlPoolAllocTexSlots(s32 count);
TexList *MdlPoolAllocTexSet(void);
ChrModel *ChrModelCreate(PoolModel *source);
s32 ChrModelCountParts(FieldNode *node);

#endif
