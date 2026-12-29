#include "common.h"

/* The map change: docs/map-loading.md. */

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

/* one of the map's entry points */
typedef struct {
    u16 id;
    u16 pad2;
    Vec position;
    u8 pad10[4];
    s16 camera;
    s16 cameraArg;
    s16 cameraFrames;
    u8 pad1A[2];
    u8 cameraData[0xC];
    f32 angle;
} EntryPoint;

typedef struct {
    u8 pad0[0x20];
    s32 heading;
} Actor;

typedef struct {
    u8 pad0[0x60];
    Vec position;
} SavedPlace;

extern s32 MsgMapReset(void); /* the result is not used */
extern s32 FieldMapListHas(s32);
extern s32 FieldMapLoad(s32);
extern void SndManagerReset(void);
extern void SndLoadGroupBank(s32);
extern void AreaMapClose(void);
extern void PartyStopMoves(void);
extern void ChrTenantPoolReset(void);
extern void FrameListsReset(void);
extern void ChrTenantSetCount(s32);
extern void ChrTenantMoveCmdClearAll(void);
extern void MapWallClear(void);
extern void MapPolyGridClear(void);
extern void FldTreasureClear(void);
extern void FldMoveCmdGlobalFreeAll(void);
extern void FieldArenaReset(void);
extern void FieldMapFreeKeptFiles(void);
extern void FieldMapResetup(void);
extern void MapEntranceClearCount(void);
extern void FieldScratchReset(void);
extern void FieldSetState(s32);
extern void ScriptVarArea32Clear(void);
extern void ScriptVarArea8Clear(void);
extern void FieldPartyMotionsReset(void);
extern void FldObjReset(void);
extern void FldObjFree(void);
extern void PartTexInit(void);
extern void FldSkyFree(void);
extern void ParticleReset(void);
extern void FieldTexListInit(void);
extern void TexMapIdsRelease(void);
extern s32 gFieldProgramArg;
extern SavedPlace *gFieldArgData;
extern s32 gFieldEntryBackHeading;
extern void PartySetPositionAll(Vec *);
extern void FldMoveCmdGlobalAdd12(s32, f32);
extern EntryPoint *MapEntranceFindById(s32);
extern Actor *PartyMemberGet(s32);
extern void FldObjMoveVelocityDirect(Actor *, void *, s32, f32);
extern s32 gFieldAreaChanged;
extern s32 gFieldEntry;
extern s32 gFieldLoadStep;
extern s32 gFieldMap;
extern s32 gFieldMapReload;
extern s32 gFieldMapRequest;

/* Asks for a change to `map`, entering at `entry`. The maps' files are read
   only when the number differs. */
s32 FieldMapRequest(s32 map, s32 entry) {
    gFieldMapReload = 0;
    if (map != gFieldMap) {
        if (FieldMapListHas(map) == 0) {
            return 0;
        }
        gFieldMapReload = 1;
    }
    gFieldMapRequest = map;
    gFieldEntry = entry;
    if ((map & 0xF000) == 0x1000) {
        FieldSetState(5);
    } else {
        FieldSetState(1);
    }
    if ((map & 0xFF00) != (gFieldMap & 0xFF00)) {
        gFieldAreaChanged = 1;
    }
    return 0;
}

/* Tears the current map down, before FieldMapLoadTick reads the next one. */
s32 FieldMapUnload(void) {
    if (FieldMapListHas(gFieldMapRequest) == 0) {
        return 0;
    }
    FieldScratchReset();
    MapEntranceClearCount();
    MapWallClear();
    MapPolyGridClear();
    PartTexInit();
    SndManagerReset();
    ChrTenantSetCount(0);
    ChrTenantMoveCmdClearAll();
    PartyStopMoves();
    FldMoveCmdGlobalFreeAll();
    ParticleReset();
    FldObjReset();
    ChrTenantPoolReset();
    FldTreasureClear();
    FldSkyFree();
    if (gFieldMapReload == 0) {
        return 0;
    }
    FieldArenaReset();
    FieldPartyMotionsReset();
    FldObjFree();
    FrameListsReset();
    TexMapIdsRelease();
    FieldTexListInit();
    FieldMapFreeKeptFiles();
    return 0;
}

/* One frame of loading; 1 when gFieldMap has become the requested map. */
s32 FieldMapLoadTick(void) {
    switch (gFieldLoadStep) {
    case 0:
        if ((gFieldMap & 0xF000) == 0x1000) {
            AreaMapClose();
        }
        gFieldLoadStep++;
    case 1:
        if (gFieldMapReload != 0) {
            if (FieldMapLoad(gFieldMapRequest) != 0) {
                gFieldLoadStep++;
            }
            return 0;
        }
        FieldMapResetup();
        gFieldLoadStep++;
    case 2:
        if (gFieldMapReload != 0) {
            gFieldMapReload = 0;
        }
        if (gFieldAreaChanged != 0) {
            SndLoadGroupBank(gFieldMapRequest & 0xFF00);
            gFieldAreaChanged = 0;
            if (!(gFieldProgramArg & 1)) {
                ScriptVarArea8Clear();
                ScriptVarArea32Clear();
            }
        }
        gFieldLoadStep++;
        return 0;
    case 3:
        MsgMapReset();
        gFieldLoadStep = 0;
        gFieldMap = gFieldMapRequest;
        return 1;
    }
}

/* The party and camera at the map's entry point gFieldEntry; -1 keeps the
   saved place. */
void FieldPlaceAtEntry(void) {
    Vec position;
    EntryPoint *entry;
    s32 i;
    Actor *actor;

    if (gFieldEntry == -1) {
        if (gFieldProgramArg & 1) {
            position.x = gFieldArgData->position.x;
            position.y = gFieldArgData->position.y;
            position.z = gFieldArgData->position.z;
            PartySetPositionAll(&position);
        }
        FldMoveCmdGlobalAdd12(0x1E, 0.0f);
        return;
    }
    entry = MapEntranceFindById(gFieldEntry);
    if (entry == NULL) {
        position.x = 0;
        position.y = 0;
        position.z = 0;
        PartySetPositionAll(&position);
        return;
    }
    PartySetPositionAll(&entry->position);
    for (i = 0; i < 4; i++) {
        Actor *member = PartyMemberGet(i);

        if (member != NULL) {
            member->heading = entry->angle * 65536.0 / 360.0;
        }
    }
    actor = PartyMemberGet(0);
    if (entry->camera >= 0) {
        if (entry->camera == 1) {
            FldMoveCmdGlobalAdd12(entry->cameraArg, 0.0f);
        }
        if (entry->cameraFrames > 0) {
            FldObjMoveVelocityDirect(actor, entry->cameraData, 0, entry->cameraFrames);
        }
    } else {
        FldMoveCmdGlobalAdd12(0x1E, 0.0f);
        switch (entry->camera) {
        case -1:
            FldObjMoveVelocityDirect(actor, entry->cameraData, 0, 20.0f);
            break;
        case -3:
            FldObjMoveVelocityDirect(actor, entry->cameraData, 0, 40.0f);
            break;
        case -2:
            break;
        }
    }
    gFieldEntryBackHeading = actor->heading + 0x8000;
}
