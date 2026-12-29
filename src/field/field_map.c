/* The map list, the field camera settings, a memory arena and requesting and loading maps. */
#include "common.h"
#include "field_msg.h"
#include "field_vec.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x4];
    u8 view[0x1C];
    s32 unk20;
    u8 unk24[0x2C];
    f32 distance;
    s32 angle;
} Camera;

typedef struct {
    u8 unk0[0xA];
    s8 name[0x22];
} DirName;

/* size 0x2C */
typedef struct {
    s32 count;
    s32 unk4[3];
    DirName entries[1];
} DirList;

/* the numbers of the maps on the disc */
typedef struct {
    s32 count;
    u32 maps[1];
} MapList;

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
    u8 unk10[0x4];
    s16 camera;
    s16 cameraArg;
    s16 cameraFrames;
    u8 unk1A[0x2];
    u8 cameraData[0xC];
    f32 angle;
} EntryPoint;

typedef struct {
    u8 unk0[0x20];
    s32 heading;
} Actor;

typedef struct {
    u8 unk0[0x60];
    Vec position;
} SavedPlace;

typedef struct MapWall MapWall;

extern u8 D_247280[];
extern s16 gFieldCamZoomMode;
extern Camera camField;
extern f32 gCamScreen;
extern f32 CamFovDistance(s32);
extern MapList *gFieldMapList;
extern s32 gFieldArenaBase;
extern u32 gFieldArenaTop;
extern u32 gFieldArenaEnd;
extern void FieldHeapFree();
extern s32 gFieldTenantKeptFile;
extern s32 gFieldObjKeptFile;
extern void FieldErrorSet(void);
extern DirList *gFieldMapDir;
extern s32 MsgMapReset(void);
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

s32 FieldMapListHas(s32 map);

s32 MapTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirMap(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirMap(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirMap(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirMap(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterDirMap(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirMap(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecAddPointMap(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

/* 1 / sqrt */
void VecSubPointMap(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

/* 1 / sqrt */
void VecSwapXWMap(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleMap(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecMidMap(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

/* 1 / sqrt */
void VecAddMap(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

/* 1 / sqrt */
void VecSubMap(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

/* 1 / sqrt */
void VecMulMap(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Map(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecCopyMap(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterMap(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeMap(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecCrossMap(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotMap(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisMap(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

u8 *FldCamConfigGet(void) {
    return D_247280;
}

s16 FieldCamGetZoomMode(void) {
    return gFieldCamZoomMode;
}

/* Puts the camera at one of its three distances. */
void FieldCamSetZoomMode(s32 zoom) {
    gFieldCamZoomMode = zoom;
    switch (zoom) {
    case 0:
        camField.distance = 2400.0f;
        camField.angle = 0x1555;
        njSetCameraAngle(camField.view, 0xE38);
        break;
    case 1:
        camField.distance = 1400.0f;
        camField.angle = 0xE38;
        njSetCameraAngle(camField.view, 0x1555);
        break;
    case 2:
        camField.distance = 4500.0f;
        camField.angle = 0x16C1;
        njSetCameraAngle(camField.view, 0x888);
        break;
    }
    gCamScreen = CamFovDistance(camField.unk20);
}

s32 FieldArenaInit(s32 base) {
    s32 end;

    gFieldArenaBase = base;
    gFieldArenaTop = base;
    end = base + 0x238000;
    gFieldArenaEnd = end;
    gFieldMapList = (MapList *)end;
    return end + 0x640;
}

void FieldArenaReset(void) {
    gFieldArenaTop = gFieldArenaBase;
    if (gFieldObjKeptFile != 0) {
        FieldHeapFree(gFieldObjKeptFile);
    }
    if (gFieldTenantKeptFile != 0) {
        FieldHeapFree(gFieldTenantKeptFile);
    }
}

static inline u32 Align32(u32 x) {
    return (x & 0x1F) ? (x & ~0x1F) + 0x20 : x;
}

/* The field's arena: gFieldArenaTop is its top, gFieldArenaEnd its end. Returns a
 * 32-byte aligned block, or 0 when it is full. */
u32 FieldArenaAlloc(u32 size) {
    u32 block = Align32(gFieldArenaTop);
    u32 next = Align32(gFieldArenaTop + size);

    if (next >= gFieldArenaEnd) {
        FieldErrorSet();
        return 0;
    }
    gFieldArenaTop = next;
    return block;
}

/* Lists the maps found in the directory: files with names of four hex digits. */
void FieldMapListRead(void) {
    DirList *dir = gFieldMapDir;
    DirName *entries = dir->entries;
    s32 found = 0;
    s32 i;

    for (i = 0; i < dir->count; i++) {
        s8 *name = entries[i].name;
        s32 c = name[0];

        if (c != '.' && toupper(c) < 'G' && (c = name[4]) == '.') {
            s32 number = 0;
            s32 j;

            for (j = 0; j < 4; j++) {
                s32 digit;

                c = toupper(name[j]);
                if (c > '9') {
                    digit = c - ('A' - 10);
                } else {
                    digit = c - '0';
                }
                number = (number << 4) + digit;
            }
            gFieldMapList->maps[found] = number;
            found++;
        }
    }
    gFieldMapList->count = found;
}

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

/* Writes the map's number as four hex digits. */
s32 FieldMapName(s32 map, s8 *name) {
    s32 shift = 12;
    s32 i = 3;

    do {
        s32 digit = (map >> shift) & 0xF;

        if (digit >= 10) {
            *name = digit + 'A' - 10;
        } else {
            *name = digit + '0';
        }
        name++;
        i--;
        shift -= 4;
    } while (i >= 0);
    *name = 0;
    return 1;
}

s32 FieldMapListGet(s32 arg0) {
    if (arg0 < 0) {
    fail:
        return -1;
    }
    if (arg0 >= gFieldMapList->count) {
        goto fail;
    }
    return (s32)gFieldMapList->maps[arg0];
}

u32 FieldMapListNearest(u32 map) {
    s32 n = gFieldMapList->count;
    s32 i;

    for (i = 0; i < n; i++) {
        u32 id = gFieldMapList->maps[i];
        if (id >= map) {
            if (id == map) {
                return id;
            }
            if (i == 0) {
                return id;
            }
            id = gFieldMapList->maps[i - 1];
            if ((id & 0xFF00) == (map & 0xFF00)) {
                return id;
            }
            if (i < n - 1) {
                return id;
            }
            return gFieldMapList->maps[i + 1];
        }
    }
    return gFieldMapList->maps[n - 1];
}

/* The index of a map number in the list, or of one of the same area near it. */
s32 FieldMapListNearestIndex(u32 map) {
    s32 i;
    s32 v;
    s32 count;
    s32 *maps;

    count = gFieldMapList->count;
    for (i = 0; i < count; i++) {
        maps = gFieldMapList->maps;
        v = maps[i];
        if (v >= map) {
            if (gFieldMapList->maps[i] == map) {
                return i;
            }
            if (i == 0) {
                return 0;
            }
            v = gFieldMapList->maps[i - 1];
            if ((v & 0xFF00) == (map & 0xFF00)) {
                return i - 1;
            }
            if (i < count - 1) {
                return i + 1;
            }
            return i;
        }
    }
    return count - 1;
}

static inline s32 IsMapAt(MapList *list, s32 index, u16 map) {
    return list->maps[index] == map;
}

/* whether a map is in the list of maps */
s32 FieldMapListHas(s32 map) {
    s32 i;

    for (i = 0; i < gFieldMapList->count; i++) {
        if (IsMapAt(gFieldMapList, i, map)) {
            return 1;
        }
    }
    return 0;
}

s32 MapEntranceGetCurrent(void) {
    return (s32)MapEntranceFindById(gFieldEntry);
}
