/* Parked: score 2725. Loads a battle's stage; btlStageSetup is kept in another register and the stack differs. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 set;
    s32 view;
} Setup0012AFA0;
typedef struct  {
    s32 words[0x16];
} Camera0012AFA0;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Item0012AFA0;
typedef struct  {
    Item0012AFA0 *items;
    u32 count;
} List0012AFA0;
typedef struct  {
    s32 ready;
    void *textures[2];
    List0012AFA0 lists[2];
    u8 pad1C[0x18];
    u8 *models;
    u32 modelCount;
} Stage0012AFA0;
typedef struct  {
    s32 words[11];
} Object0012AFA0;
extern Setup0012AFA0 btlStageSetup;
extern s32 btlStartMode;
extern s32 *btlWorkBuffer;
extern Camera0012AFA0 envStageParam;
extern Stage0012AFA0 envStage;
extern s32 gSpecialBattle;
extern s32 btlAbortStatus;
extern s32 effectTableMisses;
extern s32 btlFogRgb;
extern s32 btlFogNear;
extern s32 btlFogFar;
extern s32 ArchiveRead();
extern u8 *PackEntry();
extern void *BattleAlloc();
extern void *BtlChunkUnpackAlloc(s32 **stream);
extern s32 EffectTableFind();
extern void EnvStageBoundsInit(void);
extern void BtlUnitMoveStateInit(void);
extern void EnvSkyLoad(void);
extern void EnvSkyInit(void);

void EnvStageLoad(void) {
    struct  {
        s32 first[4];
        s32 *cursor;
        s32 second[3];
    } work;
    u8 *entry;
    Object0012AFA0 *objects;
    Object0012AFA0 *object;
    u32 *found;
    u32 i;
    u32 j;
    s32 n;
    s32 n_b;
    if (btlStageSetup.set <= 0) {
        btlStageSetup.set = 1;
    }
    if (btlStartMode == 0) {
        if (!ArchiveRead(7, btlStageSetup.set, btlWorkBuffer)) {
            return;
        }
    }
    entry = PackEntry(btlWorkBuffer, 0);
    envStageParam = *((Camera0012AFA0 *) (entry + (btlStageSetup.view * 0x58)));
    for (n_b = 0; n_b < 2; n_b++) {
        work.cursor = (s32 *) (PackEntry(btlWorkBuffer, n_b + 1, j) + 8);
        envStage.lists[n_b].count = *work.cursor;
        envStage.lists[n_b].items = BattleAlloc((*work.cursor) * (sizeof(Item0012AFA0)), 0);
        work.cursor++;
        for (j = 0; j < envStage.lists[n_b].count; j++) {
            envStage.lists[n_b].items[j].unk8 = *(work.cursor++);
        }
        envStage.textures[n_b] = BtlChunkUnpackAlloc(&work.cursor);
    }
    if ((btlStartMode == 0) || (gSpecialBattle < 0x65)) {
        if (!ArchiveRead(8, btlStageSetup.set, btlWorkBuffer)) {
            return;
        }
        envStage.modelCount = *btlWorkBuffer;
        envStage.models = BattleAlloc((*btlWorkBuffer) * 0xC);
        objects = (*((Object0012AFA0 *(**)(s32)) memAllocSlot))((*btlWorkBuffer) * (sizeof(Object0012AFA0)));
        object = objects;
        {
            u8 *model = envStage.models;
            for (i = 0; i < envStage.modelCount; i++) {
                (*((s32 (**)(Object0012AFA0 *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(object, PackEntry(btlWorkBuffer, i), 0, 0, 0);
                found = (*((u32 *(**)(s32 *, s32 *, s32)) njLoadPvrHeaderSlot))(work.first, work.second, object->words[0]);
                if (found != 0) {
                    found[-2] |= 0x8000;
                }
                (*((s32 (**)(u8 *, Object0012AFA0 *, s32, s32)) njSetTextureNameSlot))(model, object, 0, 0x40000000);
                model += 0xC;
                object++;
            }
        }
        (*((s32 (**)(void *)) memFreeSlot))(objects);
        (*((s32 (**)(void *)) njLoadTextureSlot))(&envStage.models);
    }
    EnvSkyLoad();
    if (btlAbortStatus >= 0) {
        effectTableMisses = 0;
        for (n = 0; n < 2; n++) {
            for (j = 0; j < envStage.lists[n].count; j++) {
                do {
                }
                while (0);
                envStage.lists[n].items[j].unk8 = EffectTableFind(envStage.lists[n].items[j].unk8, n);
            }
        }
        EnvStageBoundsInit();
        BtlUnitMoveStateInit();
        EnvSkyInit();
        envStage.ready = 1;
        btlFogRgb = envStageParam.words[8];
        btlFogNear = envStageParam.words[9];
        btlFogFar = envStageParam.words[10];
    }
}
