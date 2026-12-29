#include "common.h"
#include "slots.h"

/* A colour. Copied as a pointer: the loads are ordered by type, and only this one gives the disc's order.
 * matching quirk */
typedef void *Fog;

typedef struct {
    s32 set;
    s32 view;
} Setup0012AFA0;
typedef struct {
    s32 words[8];
    Fog fogColour;
    f32 fogNear;
    f32 fogFar;
    s32 rest[11];
} Camera0012AFA0;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 effect;
} Item0012AFA0;
typedef struct {
    Item0012AFA0 *items;
    u32 count;
} List0012AFA0;
typedef struct {
    s32 ready;
    void *textures[2];
    List0012AFA0 lists[2];
    u8 pad1C[0x18];
    u8 *models;
    u32 modelCount;
} Stage0012AFA0;
typedef struct {
    s32 unk0;
    s32 unk4[10];
} Object0012AFA0;
extern Setup0012AFA0 btlStageSetup;
extern s32 btlStartMode;
extern s32 *btlWorkBuffer;
extern Camera0012AFA0 envStageParam;
extern Stage0012AFA0 envStage;
extern s32 gSpecialBattle;
extern s32 btlAbortStatus;
extern s32 effectTableMisses;
extern Fog btlFogRgb;
extern f32 btlFogNear;
extern f32 btlFogFar;
extern s32 ArchiveRead();
extern u8 *PackEntry();
extern void *BattleAlloc();
extern void *BtlChunkUnpackAlloc(s32 **stream);
extern s32 EffectTableFind();
extern void EnvStageBoundsInit(void);
extern void BtlUnitMoveStateInit(void);
extern void EnvSkyLoad(void);
extern void EnvSkyInit(void);

/* Loads the battle's stage: its parameters, effect lists and models, and the sky. */
void EnvStageLoad(void) {
    struct {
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
    u32 id;
    s32 n;
    s32 list;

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
    for (list = 0; list < 2; list++) {
        work.cursor = (s32 *) (PackEntry(btlWorkBuffer, list + 1) + 8);
        envStage.lists[list].count = *work.cursor;
        envStage.lists[list].items = BattleAlloc((*work.cursor) * sizeof(Item0012AFA0));
        work.cursor++;
        for (id = 0; id < envStage.lists[list].count; id++) {
            s32 value = *work.cursor;
            work.cursor++;
            envStage.lists[list].items[id].effect = value;
        }
        envStage.textures[list] = BtlChunkUnpackAlloc(&work.cursor);
    }
    if (btlStartMode == 0 || gSpecialBattle >= 0x65) {
        if (!ArchiveRead(8, btlStageSetup.set, btlWorkBuffer)) {
            return;
        }
        envStage.modelCount = *btlWorkBuffer;
        envStage.models = BattleAlloc((*btlWorkBuffer) * 0xC);
        objects = (*((Object0012AFA0 *(**)(s32)) memAllocSlot))((*btlWorkBuffer) * sizeof(Object0012AFA0));
        object = objects;
        {
            u8 *model = envStage.models;
            for (i = 0; i < envStage.modelCount; i++) {
                (*((s32 (**)(Object0012AFA0 *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(object, PackEntry(btlWorkBuffer, i), 0, 0, 0);
                found = (*((u32 *(**)(s32 *, s32 *, s32)) njLoadPvrHeaderSlot))(work.first, work.second, object->unk0);
                if (found != 0) {
                    found -= 2;
                    *found |= 0x8000;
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
                envStage.lists[n].items[j].effect = EffectTableFind(envStage.lists[n].items[j].effect);
            }
        }
        EnvStageBoundsInit();
        BtlUnitMoveStateInit();
        EnvSkyInit();
        envStage.ready = 1;
        btlFogRgb = envStageParam.fogColour;
        btlFogNear = envStageParam.fogNear;
        btlFogFar = envStageParam.fogFar;
    }
}
