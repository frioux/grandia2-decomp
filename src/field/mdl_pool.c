/*
 * The model pool: its vector helpers, the choice of pool, allocating from it
 * and laying it out.
 */

#include "common.h"
#include "field_parts.h"
#include "field_mdlpool.h"
#include "field_msg.h"
#include "slots.h"

/* codes for FieldFatalError */
#define ERR_POOL_NODES  0xA
#define ERR_POOL_MODELS 0xB

extern void FieldFatalError(s32 code);

#define VEC_SUFFIX MdlPool
#include "field_vec_funcs.h"

s32 MdlPoolSelect(MdlPool *pool) {
    gMdlPool = pool;
}

/* takes the next free node */
FieldNode *MdlPoolAllocNode(void) {
    PoolNodeList *list = gMdlPool->nodes;
    s32 index = list->count;
    s32 count = index + 1;

    if (count > gMdlPool->nodeCapacity) {
        FieldFatalError(ERR_POOL_NODES);
    }
    list->count = count;
    return &list->nodes[index];
}

/* takes the next free character model */
ChrModel *MdlPoolAllocModel(void) {
    PoolChrList *list = gMdlPool->chrs;
    s32 index = list->count;
    s32 count = index + 1;

    if (count > gMdlPool->chrCapacity) {
        FieldFatalError(ERR_POOL_MODELS);
    }
    list->count = count;
    return &list->models[index];
}

static inline u32 Align32(u32 n) {
    return (n & 0x1F) ? (n & ~0x1F) + 0x20 : n;
}

/* Lays the pool's lists out from p, by its capacities, and returns the end. */
u32 *MdlPoolLayout(u32 *p, u32 *end) {
    MdlPool *pool = gMdlPool;
    u32 size;

    *p = 0;
    pool->models = (PoolModelList *) p;
    size = pool->modelCapacity * sizeof(PoolModel) + 4;
    p += Align32(size) >> 2;
    *p = 0;
    pool->chrs = (PoolChrList *) p;
    size = pool->chrCapacity * sizeof(ChrModel) + 4;
    p += Align32(size) >> 2;
    *p = 0;
    pool->nodes = (PoolNodeList *) p;
    size = pool->nodeCapacity * sizeof(FieldNode) + 4;
    p += Align32(size) >> 2;
    pool->words.start = p;
    pool->words.top = p;
    size = pool->wordCapacity * 4;
    p += Align32(size) >> 2;
    pool->words.end = p;
    pool->qwords.start = p;
    pool->qwords.top = p;
    size = pool->qwordCapacity * 16;
    p += Align32(size) >> 2;
    gMdlPool->qwords.end = p;
    pool->tex.start = p;
    pool->tex.top = p;
    size = pool->texSlotCapacity * sizeof(TexSlot);
    p += Align32(size) >> 2;
    pool->tex.end = p;
    return p;
}
