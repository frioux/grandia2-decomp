/*
 * The party's models: placing and animating them, loading their model, motion
 * and texture files, and who is in the party.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_chunk.h"
#include "field_heap.h"
#include "field_mdlpool.h"
#include "field_party.h"
#include "field_read.h"
#include "field_tex.h"

/* the characters' archive, and the files read from it */
#define PARTY_PARTITION   0x82
#define PARTY_FILE_TEX    1
#define PARTY_FILE_MODEL  2
#define PARTY_NAME_SIZE   16

#define SECTOR_SIZE_SHIFT 11

#define PARTY_ID_EXTRA    8 /* the first of the two who are not the player's */
#define PARTY_ID_END      10

#define PARTY_MODEL_MOTIONS 16 /* what a model has room for, and one to end the list */

/* the members whose models are in memory */
typedef struct {
    s32 count;
    struct {
        s32 used;
        FieldActor member;
    } slots[1];
} PartyModelList;

/* the memory for one member's model */
typedef struct {
    s8 id;
    s8 used;
    s8 deferred; /* its textures are kept, not yet loaded */
    s8 inParty;
    FieldArena file;
    FieldArena pool;
} PartyModelSlot;

#define PARTY_MODEL_SLOTS 5 /* the first two are for members 1 and 2 only */

/* the files of the two extra models */
typedef struct {
    char *textures;
    char *model;
} PartyExtraFiles;

typedef struct {
    u8 pad0[0x524];
    u8 members; /* a bit each, the first the highest */
} PartySave;

extern PartyModelList *gFieldPartyModels;
extern PartyModelSlot gFieldPartyModelSlots[PARTY_MODEL_SLOTS];
extern MdlPool gFieldPartyModelPools[PARTY_MODEL_SLOTS];
extern PartyTrail *gPartyTrailBuffer;
extern u32 gFieldPartyModelBuffer;
extern u32 gFieldPartyModelBufferEnd;
extern u8 *gFieldPartyTexBuffer;
extern s32 gFieldPartyTexSize;
extern FileChunkTable *gFieldPartyChunks;
extern FileChunkTable *gFieldWorkBuffer;
extern s32 gFieldDataDir;
extern char *gFieldPartyFileNames[];
extern s32 D_248700[];                         /* the archive's directory, as it is loaded */
extern MdlPool gFieldPartyExtraModelPools[2];
extern PartyExtraFiles gFieldPartyExtraFileIds[2];
extern FieldActor gFieldPartyExtraMembers[];   /* by id: only 8 and 9 are there */
extern FieldActor D_00248698[2];               /* the same two */
extern void *gFieldPartyExtraTexDataList[2];
extern s32 gFieldPartyExtraTexSizes[2];
extern PartySave *gSaveData;
extern s32 gFieldPartyLoadStarted;
extern s32 gFieldPartyLoadIndex;
extern s32 gFieldPartyLoadPhase;
extern NJS_OBJECT *gShadowModel;
extern s32 gShadowMode;
extern char D_00244E90[];
extern FieldActor D_248438[6];                 /* gParty.ghosts */
extern ChrModel D_248138[6];
extern s32 gPartyOrderKeys[];                  /* by id: who walks in front */
extern s32 D_0023A88C;
extern MdlPool gFieldMapModelPool;

extern void ChrTrailReset(PartyTrail *trail, s32 count);
extern f32 *ChrTrailGet(PartyTrail *trail, s32 back);
extern s32 TexChunksLoadFree(void *data, s32 size);
extern s32 TexChunksLoad(void *data, s32 size);
extern void SndLoadCommonBank(s32 id);
extern void SndLoadFieldBank(void);
extern s32 ScriptFlagTestBit(s32 area, s32 bit, s32 on);
extern s32 PartyMemberInit(FieldActor *member, ChrModel *model);
extern s16 PartyGetCount(void);

s32 FieldPartyModelAdd(s32 id);
s32 PartyHasMember(s32 id);
s32 PartyAddMember(s32 id);
s32 FieldPartyRemove(s32 id);

/* these copies of the shared helpers have other names so far */
#define ObjMoveToRoster ObjMoveToVecParty
#define ObjSetRotationRoster ObjSetRotationVecParty
#define ObjSetRotationXYZRoster ObjSetRotationXYZVecParty
#define ObjGetRotationRoster ObjGetRotationVecParty
#define ObjGetRotationXYZRoster ObjGetRotationXYZVecParty
#define ObjOrbitRoster ObjOrbitVecParty
#define ChrObjSetAlphaRoster ChrObjSetAlphaParty
#define ChrObjGetAlphaRoster ChrObjGetAlphaParty
#define ChrObjSetRotationRoster ChrObjSetRotationVecParty
#define ChrObjSetRotationXYZRoster ChrObjSetRotationXYZVecParty
#define ChrObjGetPositionXYZRoster ChrObjGetPositionXYZParty
#define ChrObjGetRotationRoster ChrObjGetRotationVecParty
#define ChrObjGetRotationXYZRoster ChrObjGetRotationXYZVecParty
#define ChrObjGetAngleRoster ChrObjGetAngleParty
#define ChrObjGetScaleRoster ChrObjGetScaleParty
#define ChrObjGetScaleXYZRoster ChrObjGetScaleXYZParty
#define ChrObjTranslateRoster ChrObjTranslateParty
#define ChrObjTranslateXYZRoster ChrObjTranslateXYZParty
#define ChrObjOrbitRoster ChrObjOrbitVecParty
#define ChrObjScaleByRoster ChrObjScaleByParty
#define ChrObjScaleByXYZRoster ChrObjScaleByXYZParty
#define ChrObjSetMotionRoster ChrObjSetMotionParty
#define ChrObjSetMotionNumberRoster ChrObjSetMotionNumberParty
#define ChrObjGetMotionFrameRoster ChrObjGetMotionFrameParty
#define ChrObjSetMotionFrameRoster ChrObjSetMotionFrameParty
#define ChrObjMotionHoldEndRoster ChrObjMotionHoldEndParty
#define ChrObjMotionLastFrameRoster ChrObjMotionLastFrameVecParty
#define ChrObjSetFlagsRoster ChrObjSetFlagsParty
#define ChrObjSetFlags2Roster ChrObjSetFlags2Party

#define VEC_SUFFIX Party
#include "field_vec_funcs.h"

#define OBJ_SUFFIX Roster
#include "field_obj_funcs.h"

/* a free place among the members with models */
FieldActor *FieldPartyShownAlloc(void) {
    s32 i;

    for (i = 0; i < gFieldPartyModels->count; i++) {
        if (gFieldPartyModels->slots[i].used == 0) {
            gFieldPartyModels->slots[i].used = 1;
            return &gFieldPartyModels->slots[i].member;
        }
    }
    return NULL;
}

s32 FieldPartyShownFree(s32 id) {
    PartyModelList *list = gFieldPartyModels;
    s32 i;
    s32 count = list->count;

    for (i = 0; i < count; i++) {
        if (list->slots[i].member.chrNo == id) {
            list->slots[i].used = 0;
            return 1;
        }
    }
    return 0;
}

void FieldPartyShownFreeData(FieldActor *member) {
    ((s32 *) member)[-1] = 0; /* used */
}

/* takes the last of each member's motions away */
void FieldPartyMotionsReset(void) {
    s32 i;

    for (i = 1; i < PARTY_ID_END; i++) {
        FieldActor *member = PartyGetMemberById(i);

        if (member != NULL) {
            PoolModel *source = member->model->source;
            ChrMotionEntry *entry = &source->motions[PARTY_MODEL_MOTIONS];

            entry->number = 0;
            entry->motion = NULL;
            entry->shape = NULL;
            entry->unkC = NULL;
            entry = source->motions2;
            entry->number = 0;
            entry->motion = NULL;
            entry->shape = NULL;
            entry->unkC = NULL;
        }
    }
}

/* shares out the memory for the party's models */
void FieldPartyModelsMemInit(void) {
    PartyModelSlot *slot;
    u32 memory;
    s32 i;

    gFieldPartyModels = FieldStaticAlloc32(0x800);
    gFieldPartyModels->count = 16;
    for (i = 0; i < 16; i++) {
        gFieldPartyModels->slots[i].used = 0;
    }
    memory = (u32) FieldStaticAlloc32(0xB3C00);
    gFieldPartyModelBuffer = memory;
    slot = gFieldPartyModelSlots;
    slot->id = 0;
    slot->file.base = memory;
    slot->file.next = memory;
    memory += 0x24000;
    slot->used = 0;
    slot->file.end = memory;
    slot->pool.base = memory;
    slot->pool.next = memory;
    memory += 0x4000;
    slot->deferred = 0;
    slot->pool.end = memory;
    slot->inParty = 0;
    slot++;
    slot->file.base = memory;
    slot->file.next = memory;
    memory += 0x24000;
    slot->file.end = memory;
    slot->pool.base = memory;
    slot->pool.next = memory;
    memory += 0x4000;
    slot->used = 0;
    slot->pool.end = memory;
    slot->deferred = 0;
    slot->inParty = 0;
    slot->id = 0;
    for (i = 2; i < PARTY_MODEL_SLOTS; i++) {
        gFieldPartyModelSlots[i].file.base = memory;
        gFieldPartyModelSlots[i].file.next = memory;
        memory += 0x1D400;
        gFieldPartyModelSlots[i].id = 0;
        gFieldPartyModelSlots[i].file.end = memory;
        gFieldPartyModelSlots[i].pool.base = memory;
        gFieldPartyModelSlots[i].pool.next = memory;
        memory += 0x4000;
        gFieldPartyModelSlots[i].used = 0;
        gFieldPartyModelSlots[i].inParty = 0;
        gFieldPartyModelSlots[i].pool.end = memory;
    }
    gFieldPartyModelBufferEnd = gFieldPartyModelBuffer + 0xB3C00;
    gPartyTrailBuffer = FieldStaticAlloc32(0x2600);
    ChrTrailReset(gPartyTrailBuffer, 300);
    gParty.trail = gPartyTrailBuffer;
    for (i = 0; i < PARTY_MODEL_SLOTS; i++) {
        PartyModelSlot *slot = &gFieldPartyModelSlots[i];
        MdlPool *pool = &gFieldPartyModelPools[i];

        pool->modelCapacity = 2;
        pool->chrCapacity = 4;
        pool->nodeCapacity = 80;
        pool->wordCapacity = 80;
        pool->qwordCapacity = 100;
        pool->texSlotCapacity = 10;
        MdlPoolSelect(pool);
        MdlPoolLayout((u32 *) slot->pool.base, (u32 *) slot->pool.end);
    }
    gFieldPartyTexBuffer = FieldStaticAlloc32(0x22000);
}

void FieldPartyModelRelease(s32 id) {
    FieldActor *member = PartyGetMemberById(id);
    s32 i;

    if (member != NULL) {
        njReleaseTexture(member->model->texList);
        for (i = 0; i < PARTY_MODEL_SLOTS; i++) {
            PartyModelSlot *slot = &gFieldPartyModelSlots[i];

            if (slot->used != 0 && slot->id == id) {
                slot->file.next = slot->file.base;
                slot->pool.next = slot->pool.base;
                slot->used = 0;
                slot->deferred = 0;
                slot->id = 0;
                slot->inParty = 0;
            }
        }
    }
}

s32 FieldPartyModelSlotFind(s32 id) {
    s32 i;

    for (i = 0; i < PARTY_MODEL_SLOTS; i++) {
        if (gFieldPartyModelSlots[i].used != 0 && gFieldPartyModelSlots[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* the memory a member's model goes into, -1 when all is taken */
s32 FieldPartyModelSlotChoose(s32 id) {
    s32 i;

    if (id == 1) {
        return 0;
    }
    if (id == 2) {
        return 1;
    }
    for (i = 2; i < PARTY_MODEL_SLOTS; i++) {
        if (gFieldPartyModelSlots[i].used != 1) {
            return i;
        }
    }
    return -1;
}

/* not this file's string: it lies past others that stay with the disc */
extern char D_00244E88[];

/* reads a member's textures, and keeps the file for later when `defer` */
void FieldPartyTexLoad(s32 defer, s32 id, s32 slot) {
    s32 unused[4];
    void *file;
    s32 sectors;
    s32 size;
    void *buffer;

    file = FieldAfsOpenRetry(PARTY_PARTITION, PARTY_FILE_TEX);
    sectors = afsGetSectors(file);
    if (defer != 0) {
        buffer = gFieldPartyTexBuffer;
        gFieldPartyTexSize = size = sectors << SECTOR_SIZE_SHIFT;
    } else {
        buffer = memAlloc(size = sectors << SECTOR_SIZE_SHIFT);
    }
    FieldAfsReadStart(file, sectors, buffer);
    while (FieldAfsGetState(file) != AFS_DONE) {
    }
    afsClose(file);
    if (defer == 0) {
        TexChunksLoadFree(buffer, size);
        memFree(buffer);
    }
}

/* reads a member's model and its motions into the memory of a slot */
PoolModel *FieldPartyModelDataLoad(s32 defer, s32 id, s32 index) {
    void *file;
    s32 sectors;
    void *buffer;
    FileChunkEntry *chunk;
    FileChunkEntry *end;
    FileChunkEntry *next;
    PoolModel *model;
    ChrMotionEntry *entry;
    TexIds *texIds;
    TexList *textures;
    s32 i;
    s32 count;

    file = FieldAfsOpenRetry(PARTY_PARTITION, PARTY_FILE_MODEL);
    sectors = afsGetSectors(file);
    buffer = FieldArenaAlloc32(&gFieldPartyModelSlots[index].file, sectors << SECTOR_SIZE_SHIFT);
    FieldAfsReadStart(file, sectors, buffer);
    while (FieldAfsGetState(file) != AFS_DONE) {
    }
    afsClose(file);
    count = 0;
    MdlPoolSelect(&gFieldPartyModelPools[index]);
    FileChunkParse(buffer, sectors << SECTOR_SIZE_SHIFT, gFieldPartyChunks);
    textures = NULL;
    next = gFieldPartyChunks->entries;
    end = next + gFieldPartyChunks->count;
    chunk = next++;
    while (chunk < end) {
        if (chunk->id == FILE_CHUNK_GIXL) {
            texIds = (TexIds *) chunk->data;
            if (defer == 0) {
                textures = TexListCreate(texIds);
            }
            chunk = next++;
        }
        if (chunk->id == FILE_CHUNK_NJCM) {
            model = MdlPoolAddModel((NJS_OBJECT *) chunk->data, textures);
            model->texIds = texIds;
            model->motions = MdlPoolAllocQwords(32);
            model->motions2 = MdlPoolAllocQwords(32);
            textures = NULL;
            chunk = next++;
        }
        if (chunk->id == FILE_CHUNK_MCS) {
            ModelPartOptions *parts = (ModelPartOptions *) chunk->data;

            if (*(s16 *) parts == 0) {
                model->parts = NULL;
            } else {
                model->parts = parts;
            }
            chunk = next++;
        }
        if (chunk->id == FILE_CHUNK_NMDM) {
            entry = &model->motions[count];
            entry->number = count + 1;
            entry->motion = (ChrMotion *) chunk->data;
            chunk = next++;
            if (chunk->id == FILE_CHUNK_NSSM) {
                entry->shape = (ChrMotion *) chunk->data;
                chunk = next++;
            }
            if (chunk->id == FILE_CHUNK_GAMT) {
                entry->unkC = chunk->data;
                chunk = next++;
            }
            entry++;
            count++;
            entry->number = 0;
            entry->motion = NULL;
            entry->shape = NULL;
        }
    }
    for (i = count; i < PARTY_MODEL_MOTIONS; i++) {
        entry = &model->motions[i];
        entry->number = 0xFF;
        entry->motion = NULL;
        entry->shape = NULL;
        entry->unkC = NULL;
    }
    entry = &model->motions[PARTY_MODEL_MOTIONS];
    entry->number = 0;
    entry->motion = NULL;
    entry->shape = NULL;
    entry->unkC = NULL;
    return model;
}

/* loads a member's files: the model, the textures and the footsteps */
ChrModel *FieldPartyModelLoad(s32 defer, s32 id, s32 index) {
    char name[PARTY_NAME_SIZE];
    ChrModel *model;

    gFieldPartyModelSlots[index].used = 1;
    gFieldPartyModelSlots[index].deferred = defer & 1;
    gFieldPartyModelSlots[index].id = id;
    gFieldPartyModelSlots[index].inParty = 1;
    strcpy(name, gFieldPartyFileNames[id]);
    strcat(name, D_00244E88);
    gdFsSetDir(gFieldDataDir);
    FieldAfsLoadPartitionRetry(PARTY_PARTITION, name, D_248700, 3);
    if (id == 3 && PartyHasMember(2) != 0 && ScriptFlagTestBit(0x19, 3, 1) != 0) {
        SndLoadFieldBank();
    } else {
        SndLoadCommonBank(id);
    }
    FieldPartyTexLoad(defer, id, index);
    model = ChrModelCreate(FieldPartyModelDataLoad(defer, id, index));
    model->id = id;
    return model;
}

/* loads the two extra models, and keeps the textures of the second */
void FieldPartyExtraModelsLoad(void) {
    s32 i;
    s32 j;
    s32 count;
    s32 file;
    s32 sectors;
    s32 size;
    u8 *data;
    PoolModel *source;
    ChrModel *model;
    ChrMotionEntry *entry;
    TexList *textures;
    TexIds *texIds;
    u8 *memory;
    MdlPool *pool;
    FieldActor *member;
    FileChunkEntry *chunk;

    gFieldPartyChunks = gFieldWorkBuffer;
    for (i = 0; i < 2; i++) {
        pool = &gFieldPartyExtraModelPools[i];
        MdlPoolSelect(pool);
        pool->modelCapacity = 2;
        pool->chrCapacity = 4;
        pool->nodeCapacity = 50;
        pool->wordCapacity = 50;
        pool->qwordCapacity = 68;
        pool->texSlotCapacity = 5;
        memory = FieldStaticAlloc32(0x2000);
        MdlPoolLayout((u32 *) memory, (u32 *) (memory + 0x2000));
        if (i == 1) {
            file = FieldGdFsOpen(gFieldPartyExtraFileIds[1].textures, gFieldDataDir);
            gdFsGetFileSctSize(file, &sectors);
            gdFsGetFileSize(file, &size);
            gFieldPartyExtraTexDataList[1] = data = FieldStaticAlloc32(sectors * 2048);
            gFieldPartyExtraTexSizes[1] = size;
            while (FieldGdFsRead(file, sectors, data) != 0) {
            }
            gdFsClose(file);
            TexChunksLoadFree(data, size);
        }
        file = FieldGdFsOpen(gFieldPartyExtraFileIds[i].model, gFieldDataDir);
        gdFsGetFileSctSize(file, &sectors);
        gdFsGetFileSize(file, &size);
        data = FieldHeapAlloc(sectors * 2048);
        while (FieldGdFsRead(file, sectors, data) != 0) {
        }
        gdFsClose(file);
        FileChunkParse((s32 *) data, size, gFieldPartyChunks);
        count = 0;
        textures = NULL;
        texIds = NULL;
        j = 0;
        while (j < gFieldPartyChunks->count) {
            chunk = &gFieldPartyChunks->entries[j];
            if (chunk->id == FILE_CHUNK_GIXL) {
                texIds = (TexIds *) chunk->data;
                if (i == 1) {
                    textures = TexListCreate(texIds);
                }
                j++;
            } else if (chunk->id == FILE_CHUNK_NJCM) {
                source = MdlPoolAddModel((NJS_OBJECT *) chunk->data, textures);
                if (i == 0) {
                    source->textures = NULL;
                }
                source->texIds = texIds;
                source->motions = MdlPoolAllocQwords(32);
                source->motions2 = MdlPoolAllocQwords(32);
                textures = NULL;
                j++;
            } else {
                if (chunk->id == FILE_CHUNK_MCS) {
                    if (*(s16 *) chunk->data == 0) {
                        source->parts = NULL;
                    } else {
                        source->parts = (ModelPartOptions *) chunk->data;
                    }
                    j++;
                }
                if (chunk->id == FILE_CHUNK_NMDM) {
                    source->motions[count].number = count + 1;
                    source->motions[count].motion = (ChrMotion *) chunk->data;
                    count++;
                    source->motions[count].number = 0;
                    source->motions[count].motion = NULL;
                    j++;
                }
            }
        }
        for (j = count; j < PARTY_MODEL_MOTIONS; j++) {
            entry = &source->motions[j];
            entry->number = 0xFF;
            entry->motion = NULL;
            entry->shape = NULL;
            entry->unkC = NULL;
        }
        entry = &source->motions[PARTY_MODEL_MOTIONS];
        entry->number = 0;
        entry->motion = NULL;
        entry->shape = NULL;
        entry->unkC = NULL;
        model = ChrModelCreate(source);
        member = &D_00248698[i];
        PartyMemberInit(member, model);
        model->centre[0] = 0.0f;
        model->centre[1] = 0.0f;
        model->centre[2] = 0.0f;
        model->radius = 180.0f;
        member->attr &= ~6;
    }
}

/* loads the party's models one a call; 1 when done */
/* loads the party's models one a call; 1 when done */
s32 FieldPartyLoadStep(void) {
    if (gFieldPartyLoadStarted == 0) {
        gParty.count = gFieldPartyLoadIndex = 0;
        gFieldPartyLoadStarted = 1;
    }
    if ((gSaveData->members >> (7 - gFieldPartyLoadIndex)) & 1) {
        s32 id = gFieldPartyLoadIndex + 1;

        FieldPartyModelAdd(id);
        PartyAddMember(id);
    }
    gFieldPartyLoadIndex++;
    if (gParty.count >= PARTY_MAX) {
        gFieldPartyLoadStarted = 0;
        return 1;
    }
    if (gFieldPartyLoadIndex == 8) {
        gFieldPartyLoadStarted = 0;
        return 1;
    }
    return 0;
}

/* loads everything of the party's, a step a call; 1 when done */
s32 FieldPartyLoad(void) {
    void *file;
    s32 size;
    void *data;

    gFieldPartyChunks = gFieldWorkBuffer;
    switch (gFieldPartyLoadPhase) {
    case 0:
        if (FieldPartyLoadStep() == 0) {
            break;
        }
        gFieldPartyLoadPhase++;
    case 1:
        FieldPartyExtraModelsLoad();
        gFieldPartyLoadPhase++;
        break;
    case 2:
        gdFsSetDir(gFieldDataDir);
        FieldAfsLoadPartitionRetry(PARTY_PARTITION, D_00244E90, D_248700, 4);
        file = FieldAfsOpenRetry(PARTY_PARTITION, 0);
        size = afsGetSectors(file);
        data = memAlloc(size << SECTOR_SIZE_SHIFT);
        FieldAfsReadStart(file, size, data);
        while (FieldAfsGetState(file) != AFS_DONE) {
        }
        afsClose(file);
        TexChunksLoad(data, size << SECTOR_SIZE_SHIFT);
        memFree(data);
        gFieldPartyLoadPhase++;
        break;
    case 3: /* the model of the shadows */
        file = FieldAfsOpenRetry(PARTY_PARTITION, 1);
        size = afsGetSectors(file);
        data = FieldHeapAlloc(size << SECTOR_SIZE_SHIFT);
        FieldAfsReadStart(file, size, data);
        while (FieldAfsGetState(file) != AFS_DONE) {
        }
        afsClose(file);
        FileChunkParse(data, size << SECTOR_SIZE_SHIFT, gFieldPartyChunks);
        gFieldPartyLoadPhase = 0;
        gShadowMode = 2;
        gShadowModel = (NJS_OBJECT *) gFieldPartyChunks->entries[0].data;
        return 1;
    }
    return 0;
}

/* puts the members in order, and makes the ghosts: copies of the member who
 * follows the leader, or of the leader alone */
void FieldPartyArrange(void) {
    s32 which;
    s32 i;
    s32 j;
    s32 k;
    s32 inserted;
    s32 key;
    s16 count;

    gShadowModel->evalflags &= ~FIELD_NODE_NO_TRANSLATE;
    count = gParty.count;
    if (count >= 2) {
        which = 1;
    }
    if (count == 1) {
        which = 0;
    }
    if (count > 0) {
        for (i = 0; i < 6; i++) {
            D_248138[i] = *gFieldPartyModels->slots[which].member.model;
            D_248438[i] = gFieldPartyModels->slots[which].member;
            D_248438[i].model = &D_248138[i];
        }
    }
    count = gParty.count;
    for (i = 0; i < count; i++) {
        gFieldPartyModels->slots[i].member.shadow = gShadowModel;
        key = gPartyOrderKeys[gFieldPartyModels->slots[i].member.chrNo];
        inserted = 0;
        for (j = 0; j < i; j++) {
            if (key < gPartyOrderKeys[gFieldPartyModels->slots[j].member.chrNo]) {
                for (k = j; k < i; k++) {
                    gParty.members[k + 1] = gParty.members[k];
                }
                gParty.members[j] = &gFieldPartyModels->slots[i].member;
                inserted = 1;
            }
        }
        if (!inserted) {
            gParty.members[j] = &gFieldPartyModels->slots[i].member;
        }
    }
    if (count != 0) {
        for (i = 5; i >= 0; i--) {
            gParty.ghosts[i] = &D_248438[i];
        }
    }
}

PoolModel *FieldPartySlotGetModel(s32 index) {
    MdlPoolSelect(&gFieldPartyModelPools[index]);
    return MdlPoolGetModel(0);
}

/* frees the memory of the members who have left */
void FieldPartyModelsRelease(void) {
    s32 i;

    for (i = 0; i < PARTY_MODEL_SLOTS; i++) {
        PartyModelSlot *slot = &gFieldPartyModelSlots[i];

        if (slot->used != 0 && slot->inParty == 0) {
            s32 id = slot->id;

            njReleaseTexture(PartyGetMemberById(id)->model->texList);
            slot->file.next = slot->file.base;
            slot->pool.next = slot->pool.base;
            slot->used = 0;
            slot->id = 0;
            slot->inParty = 0;
            MdlPoolSelect(&gFieldPartyModelPools[i]);
            FieldPartyShownFree(id);
            MdlPoolLayout((u32 *) slot->pool.base, (u32 *) slot->pool.end);
        }
    }
}

/* loads a member's model unless it is in memory; 0 when there is no room */
s32 FieldPartyModelAdd(s32 id) {
    if (FieldPartyModelSlotFind(id) == -1) {
        FieldActor *member;
        s32 index = FieldPartyModelSlotChoose(id);

        if (index == -1) {
            return 0;
        }
        member = FieldPartyShownAlloc();
        PartyMemberInit(member, FieldPartyModelLoad(0, id, index));
        if (index == 0) {
            member->attr |= 0x800;
        }
    }
    return 1;
}

/* the same, for PartySwapMember to load the textures */
s32 FieldPartyModelAddDeferred(s32 id) {
    if (FieldPartyModelSlotFind(id) == -1) {
        FieldActor *member;
        s32 index = FieldPartyModelSlotChoose(id);

        if (index == -1) {
            return 0;
        }
        member = FieldPartyShownAlloc();
        PartyMemberInit(member, FieldPartyModelLoad(1, id, index));
        if (index == 0) {
            member->attr |= 0x800;
        }
    }
    return 1;
}

/* whether the character is in the party */
s32 PartyHasMember(s32 id) {
    s16 count = PartyGetCount();
    s32 i;

    for (i = 0; i < count; i++) {
        FieldActor *member = PartyMemberGet(i);

        if (member != NULL && member->chrNo == id) {
            return 1;
        }
    }
    return 0;
}

/* swaps the party member shown in place of another, keeping its position */
/* puts a member whose model was loaded ahead in the place of another */
s32 PartySwapMember(s32 from, s32 to) {
    FieldActor *member = PartyGetMemberById(from);
    ChrModel *model;
    f32 z;
    f32 x;
    f32 y;
    TexList *textures;

    if (member == NULL) {
        return 0;
    }
    x = member->model->pos[0];
    y = member->model->pos[1];
    z = member->model->pos[2];
    FieldPartyRemove(from);
    FieldPartyModelsRelease();
    PartyAddMember(to);
    TexChunksLoadFree(gFieldPartyTexBuffer, gFieldPartyTexSize);
    member = PartyGetMemberById(to);
    MdlPoolSelect(&gFieldPartyModelPools[FieldPartyModelSlotFind(to)]);
    model = member->model;
    textures = TexListCreate(model->source->texIds);
    model->texList = textures;
    model->source->textures = textures;
    model->pos[0] = x;
    model->pos[1] = y;
    model->pos[2] = z;
    return 0;
}

/* takes a member in, at the place that is theirs in the line */
s32 PartyAddMember(s32 id) {
    s32 result = PartyHasMember(id);
    s32 index;
    FieldActor *member;
    s32 count;
    s32 key;
    s32 i;
    s32 j;
    f32 *at;

    if (result != 0) {
        return result;
    }
    index = FieldPartyModelSlotFind(id);
    if (index == -1) {
        if (FieldPartyModelAdd(id) == 0) {
            return 0;
        }
    } else {
        PartyModelSlot *slot = &gFieldPartyModelSlots[index];

        if (slot->inParty == 0) {
            slot->inParty = 1;
        }
    }
    member = PartyGetMemberById(id);
    count = gParty.count;
    if (count >= PARTY_MAX) {
        return 0;
    }
    key = gPartyOrderKeys[member->chrNo];
    for (i = 0; i < count; i++) {
        if (key < gPartyOrderKeys[PartyMemberGet(i)->chrNo]) {
            for (j = count - 1; j >= i; j--) {
                gParty.members[j + 1] = gParty.members[j];
            }
            gParty.members[i] = member;
            gParty.count++;
            return 0;
        }
    }
    gParty.members[count] = member;
    gParty.count++;
    D_0023A88C = 0;
    at = ChrTrailGet(gParty.trail, 0);
    {
        ChrModel *model = member->model;

        model->pos[0] = at[0];
        model->pos[1] = at[1];
        model->pos[2] = at[2];
    }
    return 0;
}

/* takes the party member `id` out of the list */
/* takes a member out of the line; the model stays until FieldPartyModelsRelease */
s32 FieldPartyRemove(s32 id) {
    s32 index = FieldPartyModelSlotFind(id);

    if (index != -1) {
        s32 count;
        s32 i;

        gFieldPartyModelSlots[index].inParty = 0;
        count = PartyGetCount();
        for (i = 0; i < count; i++) {
            FieldActor *member = PartyMemberGet(i);

            if (member == NULL) {
                break;
            }
            if (member->chrNo == id) {
                s32 j;

                for (j = i; j < count - 1; j++) {
                    gParty.members[j] = gParty.members[j + 1];
                }
                gParty.members[count - 1] = NULL;
                gParty.count--;
            }
        }
        return 0;
    }
    return 0;
}

/* the member of a number, if their model is in memory */
FieldActor *PartyGetMemberById(s32 id) {
    s32 i;

    if (id <= 0) {
        return NULL;
    }
    if (id >= PARTY_ID_END) {
        return NULL;
    }
    if (id >= PARTY_ID_EXTRA) {
        return &gFieldPartyExtraMembers[id];
    }
    for (i = 0; i < gFieldPartyModels->count; i++) {
        if (gFieldPartyModels->slots[i].used != 0 && gFieldPartyModels->slots[i].member.chrNo == id) {
            return &gFieldPartyModels->slots[i].member;
        }
    }
    return NULL;
}

void FieldPartyExtraTexRelease(void) {
    FieldActor *member = PartyGetMemberById(9);

    njReleaseTexture(member->model->texList);
    member->model->texList = NULL;
}

void FieldPartyExtraTexReload(void) {
    ChrModel *model;

    TexChunksLoad(gFieldPartyExtraTexDataList[1], gFieldPartyExtraTexSizes[1]);
    model = PartyGetMemberById(9)->model;
    MdlPoolSelect(&gFieldPartyExtraModelPools[1]);
    MdlPoolResetData();
    model->texList = model->source->textures = TexListCreate(model->source->texIds);
}

/* the textures of the map's models: counted once more, given back, and forgotten */
void MapModelLoadTextures(void) {
    s32 i;
    PoolModel *model;

    MdlPoolSelect(&gFieldMapModelPool);
    for (i = 0; (model = MdlPoolGetModel(i)) != NULL; i++) {
        if (model->textures != NULL) {
            njLoadTexture(model->textures);
        }
    }
}

void MapModelReleaseTextures(void) {
    s32 i;
    PoolModel *model;

    MdlPoolSelect(&gFieldMapModelPool);
    for (i = 0; (model = MdlPoolGetModel(i)) != NULL; i++) {
        if (model->textures != NULL) {
            njReleaseTexture(model->textures);
        }
    }
}

void MapModelFreeTextures(void) {
    s32 i;
    PoolModel *model;

    MdlPoolSelect(&gFieldMapModelPool);
    for (i = 0; (model = MdlPoolGetModel(i)) != NULL; i++) {
        if (model->textures != NULL) {
            njReleaseTexture(model->textures);
        }
        model->tree = NULL;
    }
}
