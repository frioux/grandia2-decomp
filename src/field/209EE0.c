#include "common.h"

struct ModelNode;

typedef struct {
    s32 unk0;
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
    u8 pad0[0x18];
    PoolModelList *models;
} MdlPool;

extern MdlPool *gMdlPool;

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
