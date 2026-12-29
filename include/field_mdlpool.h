/* The model pool: one block holding the loaded models, the character models
 * copied from them and their nodes. */
#ifndef FIELD_MDLPOOL_H
#define FIELD_MDLPOOL_H

#include "common.h"

struct ModelNode;

typedef struct {
    s32 data[0x11];
} PoolNode;

typedef struct {
    u8 data[0x80];
} PoolChr;

typedef struct {
    s32 count;
    PoolNode entries[1];
} PoolNodeList;

typedef struct {
    s32 count;
    PoolChr entries[1];
} PoolChrList;

typedef struct {
    s16 unk0;
    s16 id;
    void *data;
    s32 textures;
    void *parts;
    struct ModelNode *unk10;
    s16 *motion;
    void *texlist;
} PoolModel;

typedef struct {
    s32 count;
    PoolModel models[1];
} PoolModelList;

typedef struct {
    u8 *start;
    u8 *top;
    u8 *end;
} PoolArena;

/* The pool: how many of each thing it holds, where each lies in its one block,
 * and how much of each is in use. */
typedef struct {
    s32 modelCapacity;   /* loaded models */
    s32 chrCapacity;     /* character models made from them */
    s32 nodeCapacity;    /* their tree nodes */
    s32 wordCapacity;
    s32 qwordCapacity;
    s32 texSlotCapacity;
    PoolModelList *models;
    PoolChrList *chrs;
    PoolNodeList *nodes;
    u8 *wordStart;
    u8 *wordTop;
    u8 *wordEnd;
    u8 *qwordStart;
    u8 *qwordTop;
    u8 *qwordEnd;
    PoolArena tex;       /* texture slots */
} MdlPool;

extern MdlPool *gMdlPool;

#endif
