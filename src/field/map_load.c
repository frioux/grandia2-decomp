/* Loading a map: its files, their cache, and setting up what they hold. */
#include "common.h"
#include "field_obj.h"
#include "field_msg.h"
#include "field_vec.h"
#include "slots.h"
#include "field_gph.h"
#include "field_map.h"

#define TAG_HEAD 0x44485047
#define TAG_TRACK 0x4C58494D
#define TAG_LINE 0x4D444D4E
#define TAG_NAME 0x4D53534E
#define TAG_END 0x544D4147

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 unk0[0x8];
    Vec position;
    u8 unk14[0x34];
    Vec delta;
} Mover;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

/* one chunk of a loaded file */
typedef struct {
    u32 tag;
    void *data;
    u32 size;
} FieldChunk;

/* a model of the map's pool, as far as loading fills it in */
typedef struct {
    u8 pad0[0x14];
    u16 *motion;
    void *texlist;
} MapPoolModel;

typedef struct {
    s32 frame;
    void *unk4;
    void *unk8;
    s32 unkC;
} Line;

typedef struct {
    u8 unk0[0xC];
    Line *lines;
    void *name;
} Track;

typedef struct Model {
    u8 pad0[0x24];
    struct {
        u8 pad0[0x3C];
        Track *track;
    } *model;
} Model;

typedef struct {
    s32 count;
    FieldChunk chunks[1];
} FieldChunkList;

void MtxPushMatrix(s32 matrix);
void MtxTransformFull(Vec4 *out, Vec4 *in);
extern Motion *ChrModelGetMotion(Animated *, s16);
extern u8 *gFieldMapData;
extern char gFieldMapVersionText[];
extern s32 __extendsfdf2(f32);
extern void *FieldHeapAlloc(s32 size);
extern u8 *gFieldObjArenaFile;
extern s32 gFieldCacheMap;
extern s32 gFieldCacheState;
extern u8 *gFieldCache;
extern s32 gFieldObjArenaFileSize;
extern u32 gFieldCacheSize;
extern s32 gFieldMap;
extern void FieldHeapFree(void *block);
extern u8 *gFieldTenantKeptFile;
extern u8 *gFieldObjKeptFile;
extern s32 gFieldKeptFilesStep;
extern s32 gFieldKeptTablesChunk;
extern s32 gFieldMapReads[];
extern s32 gFieldTenantKeptFileSize;
extern s32 gFieldObjKeptFileSize;
extern s32 gFieldWorkBuffer;
extern s32 gFieldChunkList;
extern s32 gFldModelPool;
extern s32 gFieldMapModelPool;
extern s32 FieldReadState(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadSectors(s32 read);
extern s32 FieldReadFree(s32 read);
extern void FileChunkParse(void *, s32, s32);
extern void MdlPoolSelect(void *);
/* The map's files, one step of the load per call: docs/map-loading.md. The
archive is opened as AFS partition 0x81 and its entries are read in this
order: 0 (the data block), 5, 1, 2, 3, 4, 6. */
extern char gFieldArchiveName[];
extern u8 gFieldMapPartitionInfo[];
extern u32 gFieldCacheSwapSize;
extern u8 *gFieldCacheSwap;
extern s8 gFieldMapStep;
extern s8 D_00239531;
extern s32 gFieldMapWait;
extern u8 *gFieldTenantArenaFile;
extern s32 gFieldMapVersion;
extern s32 gFieldTenantArenaFileSize;
extern s32 gFieldTexFileSize;
extern s32 gFieldTimeOfDayFileSize;
extern s32 gFldBgFileSize;
extern void *gFieldMapDir;
/* the archive extension */
extern s32 FieldMapName(s32 map, char *out);
extern void *FieldArenaAlloc(s32 size);
extern void FieldClearWords(void *dst, s32 size);
extern void TexChunksLoadFree(void *, s32);
extern void FileChunk8List(void *, s32, s32);
extern void SndBankFlush(void *bank);
extern void FieldMapSetup(void);
extern s32 TexListCreate(void *);
extern MapPoolModel *MdlPoolAddModel(void *, s32);
Model *PartyGetMemberById(s32);
Track *MdlPoolGetModel(); /* called with and without the number */
void *MdlPoolAllocQwords(s32);
extern void MdlFileLoadTables(s32, s32, s32, s32);

void FieldMapKeptTablesLoad(s32 arg0);
s32 FieldMapPoolSetup(void *context, s32 *list);
void FieldMapChunksSetup(FieldChunkList *d);
s32 MdlFileLoadTracks(FieldChunk *c, FieldChunk *end);

s32 MapLoadTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirMapLoad(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirMapLoad(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirMapLoad(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirMapLoad(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterDirMapLoad(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirMapLoad(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecAddPointMapLoad(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

/* 1 / sqrt */
void VecSubPointMapLoad(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

/* 1 / sqrt */
void VecSwapXWMapLoad(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleMapLoad(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecMidMapLoad(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

/* 1 / sqrt */
void VecAddMapLoad(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

/* 1 / sqrt */
void VecSubMapLoad(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

/* 1 / sqrt */
void VecMulMapLoad(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3MapLoad(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecCopyMapLoad(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterMapLoad(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeMapLoad(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecCrossMapLoad(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotMapLoad(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisMapLoad(f32 *in, f32 *out) {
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

static inline void MoveTo(Mover *mover, f32 x, f32 y, f32 z) {
    mover->delta.x = x - mover->position.x;
    mover->delta.y = y - mover->position.y;
    mover->position.x = x;
    mover->delta.z = z - mover->position.z;
    mover->position.y = y;
    mover->position.z = z;
}

void ObjMoveToVecMapLoad(Mover *mover, Vec *to) {
    MoveTo(mover, to->x, to->y, to->z);
}

void ObjMoveToXYZMapLoad(FieldObjMoved *node, f32 x, f32 y, f32 z) {
    node->delta[0] = x - node->pos[0];
    node->delta[1] = y - node->pos[1];
    node->delta[2] = z - node->pos[2];
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationVecMapLoad(FieldObj *node, f32 *deg) {
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

/* The same from three values. */
void ObjSetRotationXYZVecMapLoad(FieldObj *node, f32 x, f32 y, f32 z) {
    node->ang[0] = (s32)(x * 65536.0 / 360.0);
    node->ang[1] = (s32)(y * 65536.0 / 360.0);
    node->ang[2] = (s32)(z * 65536.0 / 360.0);
}

void ObjSetAngleMapLoad(FieldObj *node, s32 *ang) {
    node->ang[0] = ang[0];
    node->ang[1] = ang[1];
    node->ang[2] = ang[2];
}

void ObjSetScaleMapLoad(FieldObj *node, f32 *scl) {
    node->scl[0] = scl[0];
    node->scl[1] = scl[1];
    node->scl[2] = scl[2];
}

void ObjSetScaleXYZMapLoad(FieldObj *node, f32 x, f32 y, f32 z) {
    node->scl[0] = x;
    node->scl[1] = y;
    node->scl[2] = z;
}

void ObjGetPositionMapLoad(FieldObj *node, f32 *pos) {
    pos[0] = node->pos[0];
    pos[1] = node->pos[1];
    pos[2] = node->pos[2];
}

void ObjGetPositionXYZMapLoad(FieldObj *node, f32 *x, f32 *y, f32 *z) {
    *x = node->pos[0];
    *y = node->pos[1];
    *z = node->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationVecMapLoad(FieldObj *node, f32 *deg) {
    deg[0] = node->ang[0] * 360.0 / 65536.0;
    deg[1] = node->ang[1] * 360.0 / 65536.0;
    deg[2] = node->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZVecMapLoad(FieldObj *node, f32 *x, f32 *y, f32 *z) {
    *x = node->ang[0] * 360.0 / 65536.0;
    *y = node->ang[1] * 360.0 / 65536.0;
    *z = node->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleMapLoad(FieldObj *node, s32 *ang) {
    ang[0] = node->ang[0];
    ang[1] = node->ang[1];
    ang[2] = node->ang[2];
}

void ObjGetScaleMapLoad(FieldObj *node, f32 *scl) {
    scl[0] = node->scl[0];
    scl[1] = node->scl[1];
    scl[2] = node->scl[2];
}

void ObjGetScaleXYZMapLoad(FieldObj *node, f32 *x, f32 *y, f32 *z) {
    *x = node->scl[0];
    *y = node->scl[1];
    *z = node->scl[2];
}

void ObjTranslateMapLoad(FieldObj *node, f32 *move) {
    node->pos[0] += move[0];
    node->pos[1] += move[1];
    node->pos[2] += move[2];
}

void ObjTranslateXYZMapLoad(FieldObj *node, f32 x, f32 y, f32 z) {
    node->pos[0] += x;
    node->pos[1] += y;
    node->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitVecMapLoad(FieldObj *node, f32 *center, f32 *deg) {
    Vec4 v;

    v.x = node->pos[0] - center[0];
    v.y = node->pos[1] - center[1];
    v.z = node->pos[2] - center[2];
    v.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(deg[0] * 65536.0 / 360.0), (s32)(deg[1] * 65536.0 / 360.0),
                 (s32)(deg[2] * 65536.0 / 360.0));
    MtxTransformFull(&v, &v);
    node->pos[0] = v.x + center[0];
    node->pos[1] = v.y + center[1];
    node->pos[2] = v.z + center[2];
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

void ObjScaleByMapLoad(FieldObj *node, f32 *scl) {
    node->scl[0] *= scl[0];
    node->scl[1] *= scl[1];
    node->scl[2] *= scl[2];
}

void ObjScaleByXYZMapLoad(FieldObj *node, f32 x, f32 y, f32 z) {
    node->scl[0] *= x;
    node->scl[1] *= y;
    node->scl[2] *= z;
}

void ChrObjSetAlphaMapLoad(u8 *p, s8 value) {
    *(s8 *)(p + 0x36) = value;
}

void ChrObjGetAlphaMapLoad(FieldObj2 *node, s32 *value) {
    *value = node->alpha;
}

void ChrObjSetPositionMapLoad(FieldObj2 *node, f32 *pos) {
    node->pos[0] = pos[0];
    node->pos[1] = pos[1];
    node->pos[2] = pos[2];
}

void ChrObjSetPositionXYZMapLoad(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ChrObjSetRotationVecMapLoad(FieldObj2 *node, f32 *deg) {
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

/* The same from three values. */
void ChrObjSetRotationXYZVecMapLoad(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->ang[0] = (s32)(x * 65536.0 / 360.0);
    node->ang[1] = (s32)(y * 65536.0 / 360.0);
    node->ang[2] = (s32)(z * 65536.0 / 360.0);
}

void ChrObjSetAngleMapLoad(FieldObj2 *node, s32 *ang) {
    node->ang[0] = ang[0];
    node->ang[1] = ang[1];
    node->ang[2] = ang[2];
}

void ChrObjSetScaleMapLoad(FieldObj2 *node, f32 *scl) {
    node->scl[0] = scl[0];
    node->scl[1] = scl[1];
    node->scl[2] = scl[2];
}

void ChrObjSetScaleXYZMapLoad(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->scl[0] = x;
    node->scl[1] = y;
    node->scl[2] = z;
}

void ChrObjGetPositionMapLoad(FieldObj2 *node, f32 *pos) {
    pos[0] = node->pos[0];
    pos[1] = node->pos[1];
    pos[2] = node->pos[2];
}

void ChrObjGetPositionXYZMapLoad(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->pos[0];
    *y = node->pos[1];
    *z = node->pos[2];
}

/* The node's angles in degrees. */
void ChrObjGetRotationVecMapLoad(FieldObj2 *node, f32 *deg) {
    deg[0] = node->ang[0] * 360.0 / 65536.0;
    deg[1] = node->ang[1] * 360.0 / 65536.0;
    deg[2] = node->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ChrObjGetRotationXYZVecMapLoad(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->ang[0] * 360.0 / 65536.0;
    *y = node->ang[1] * 360.0 / 65536.0;
    *z = node->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetAngleMapLoad(FieldObj2 *node, s32 *ang) {
    ang[0] = node->ang[0];
    ang[1] = node->ang[1];
    ang[2] = node->ang[2];
}

void ChrObjGetScaleMapLoad(FieldObj2 *node, f32 *scl) {
    scl[0] = node->scl[0];
    scl[1] = node->scl[1];
    scl[2] = node->scl[2];
}

void ChrObjGetScaleXYZMapLoad(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->scl[0];
    *y = node->scl[1];
    *z = node->scl[2];
}

void ChrObjTranslateMapLoad(FieldObj2 *node, f32 *move) {
    node->pos[0] += move[0];
    node->pos[1] += move[1];
    node->pos[2] += move[2];
}

void ChrObjTranslateXYZMapLoad(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->pos[0] += x;
    node->pos[1] += y;
    node->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ChrObjOrbitVecMapLoad(FieldObj2 *node, f32 *center, f32 *deg) {
    Vec4 v;

    v.x = node->pos[0] - center[0];
    v.y = node->pos[1] - center[1];
    v.z = node->pos[2] - center[2];
    v.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(deg[0] * 65536.0 / 360.0), (s32)(deg[1] * 65536.0 / 360.0),
                 (s32)(deg[2] * 65536.0 / 360.0));
    MtxTransformFull(&v, &v);
    node->pos[0] = v.x + center[0];
    node->pos[1] = v.y + center[1];
    node->pos[2] = v.z + center[2];
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

void ChrObjScaleByMapLoad(FieldObj2 *node, f32 *scl) {
    node->scl[0] *= scl[0];
    node->scl[1] *= scl[1];
    node->scl[2] *= scl[2];
}

void ChrObjScaleByXYZMapLoad(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->scl[0] *= x;
    node->scl[1] *= y;
    node->scl[2] *= z;
}

void ChrObjSetMotionMapLoad(FieldObj2 *node, s16 motion, f32 frame) {
    node->motion = motion;
    node->frame = frame;
}

void ChrObjSetMotionNumberMapLoad(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 ChrObjGetMotionFrameMapLoad(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void ChrObjSetMotionFrameMapLoad(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}

/* holds the motion on its last frame */
void ChrObjMotionHoldEndMapLoad(Animated *object) {
    Motion *motion = ChrModelGetMotion(object, object->motion);

    if (motion != NULL) {
        if (object->flags & 0x800) {
            if (object->frame + 2.0f >= motion->frames) {
                object->frame = motion->frames - 2.0f;
            }
        } else {
            if (object->frame + 1.0f >= motion->frames) {
                object->frame = motion->frames - 1.0f;
            }
        }
    }
}

f32 ChrObjMotionLastFrameVecMapLoad(Animated *object) {
    Motion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ChrObjSetFlagsMapLoad(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->flags |= mask;
    } else {
        node->flags &= ~mask;
    }
}

void ChrObjSetFlags2MapLoad(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->motion |= mask;
    } else {
        node->motion &= ~mask;
    }
}

char *FieldMapVersionString(void) {
    if (gFieldMapData == 0) {
        return 0;
    }
    (*(void (**)(char *, char *, s32))sprintfSlot)(gFieldMapVersionText, STR_002446D0,
                                                __extendsfdf2(*(s32 *)(gFieldMapData + 4) * 0.001f));
    return gFieldMapVersionText;
}

s32 FieldMapGetData(void) {
    return (s32)gFieldMapData;
}

void FieldMapCacheSave(void) {
    if (gFieldCache == 0) {
        gFieldCacheState = 1;
        gFieldCacheMap = 0xFFFF;
        gFieldCache = FieldHeapAlloc(0x100000);
    }
    if (gFieldObjArenaFileSize > 0) {
        (*((s32 (**)(u8 *, u8 *, u32)) njMemCopySQSlot))(gFieldCache, gFieldObjArenaFile, ((u32) (((((s32) (gFieldObjArenaFileSize - 1)) >> 0xB) + 1) << 0xB)) >> 5);
        gFieldCacheSize = gFieldObjArenaFileSize;
        gFieldCacheState |= 1;
        gFieldCacheMap = gFieldMap;
    }
}

void FieldMapCacheFree(void) {
    if (gFieldCacheState != 0) {
        FieldHeapFree(gFieldCache);
        gFieldCacheMap = 0xFFFF;
        gFieldCacheState = 0;
        gFieldCache = 0;
    }
}

void FieldMapFreeKeptFiles(void) {
    if (gFieldObjKeptFile != 0) {
        FieldHeapFree(gFieldObjKeptFile);
        gFieldObjKeptFile = 0;
    }
    if (gFieldTenantKeptFile != 0) {
        FieldHeapFree(gFieldTenantKeptFile);
        gFieldTenantKeptFile = 0;
    }
}

/* Loads the two files of a map's second area, one step a call. */
s32 FieldMapKeptFilesLoad(void) {
    s32 handle;
    s32 sectors;
    u8 *buffer;
    PackedFile *packed;

    switch (gFieldKeptFilesStep) {
    case 0:
        gFieldMapReads[4] = FieldReadStart(0x81, 3, FieldHeapAlloc);
        gFieldMapReads[5] = FieldReadStart(0x81, 4, FieldHeapAlloc);
        gFieldKeptFilesStep++;
        break;
    case 1:
        handle = gFieldMapReads[4];
        if (FieldReadState(handle) != 2) {
            break;
        }
        sectors = FieldReadSectors(handle);
        gFieldObjKeptFile = 0;
        if (sectors != 0) {
            buffer = FieldReadData(handle);
            packed = (PackedFile *)buffer;
            if (packed->magic == PACKED_MAGIC) {
                sectors = ((packed->size - 1) >> 11) + 1;
                buffer = FieldHeapAlloc(sectors << 11);
                sysLzExpand(buffer, packed->data);
                FieldHeapFree(packed);
            }
            gFieldObjKeptFile = buffer;
            gFieldChunkList = gFieldWorkBuffer;
            FileChunkParse(buffer, gFieldObjKeptFileSize, gFieldChunkList);
            MdlPoolSelect(&gFldModelPool);
        }
        FieldReadFree(handle);
        gFieldKeptFilesStep++;
    case 2:
        handle = gFieldMapReads[5];
        if (FieldReadState(handle) != 2) {
            break;
        }
        sectors = FieldReadSectors(handle);
        gFieldTenantKeptFile = 0;
        if (sectors != 0) {
            buffer = FieldReadData(handle);
            packed = (PackedFile *)buffer;
            if (packed->magic == PACKED_MAGIC) {
                sectors = ((packed->size - 1) >> 11) + 1;
                buffer = FieldHeapAlloc(sectors << 11);
                sysLzExpand(buffer, packed->data);
                FieldHeapFree(packed);
            }
            gFieldTenantKeptFile = buffer;
            gFieldChunkList = gFieldWorkBuffer;
            FileChunkParse(buffer, gFieldTenantKeptFileSize, gFieldChunkList);
            MdlPoolSelect(&gFieldMapModelPool);
        }
        FieldReadFree(handle);
        gFieldKeptFilesStep = 0;
        if (gFieldKeptTablesChunk != 0) {
            FieldMapKeptTablesLoad(gFieldKeptTablesChunk);
        }
        return 1;
    }
    return 0;
}

s32 FieldMapLoad(s32 map) {
    s32 handle;
    s32 sectors;
    u8 *data;
    u8 *buffer;
    u8 *file;
    PackedFile *packed;

    switch (gFieldMapStep) {
    case 0:
            if (gFieldMapWait != 0) {
                gFieldMapWait--;
                break;
            }
            FieldMapName(map, gFieldArchiveName);
            (*(s32 (**)(char *, char *)) strcatSlot)(gFieldArchiveName, STR_002446D8);
            (*(s32 (**)(void *)) gdFsSetDirSlot)(gFieldMapDir);
            if ((*(s32 (**)(s32, char *, u8 *, s32)) afsLoadPartitionSlot)(0x81, gFieldArchiveName, gFieldMapPartitionInfo, 9) != 0) {
                gFieldMapWait = 30;
                break;
            }
            gFieldMapWait = 0;
            gFieldMapStep++;
    case 1:
            gFieldMapReads[0] = FieldReadStart(0x81, 0, FieldHeapAlloc);
            gFieldMapReads[1] = FieldReadStart(0x81, 5, FieldHeapAlloc);
            if (!(gFieldCacheState & 1) || gFieldCacheMap != map) {
                FieldMapCacheSave();
                gFieldMapReads[2] = FieldReadStart(0x81, 1, FieldHeapAlloc);
            } else {
                sectors = ((gFieldObjArenaFileSize - 1) >> 11) + 1;
                gFieldCacheSwap = FieldHeapAlloc(sectors << 11);
                njMemCopySQ(gFieldCacheSwap, gFieldObjArenaFile, (sectors << 11) >> 5);
                gFieldCacheSwapSize = gFieldObjArenaFileSize;
            }
            gFieldMapReads[3] = FieldReadStart(0x81, 2, FieldHeapAlloc);
            gFieldMapReads[4] = FieldReadStart(0x81, 3, FieldHeapAlloc);
            gFieldMapReads[5] = FieldReadStart(0x81, 4, FieldHeapAlloc);
            gFieldMapReads[6] = FieldReadStart(0x81, 6, FieldHeapAlloc);
            gFieldMapStep++;
            break;
    case 2:
            handle = gFieldMapReads[0];
            if (FieldReadState(handle) != 2) {
                break;
            }
            sectors = FieldReadSectors(handle);
            data = FieldReadData(handle);
            file = data;
            packed = (PackedFile *) data;
            if (packed->magic == PACKED_MAGIC) {
                sectors = ((packed->size - 1) >> 11) + 1;
                buffer = FieldArenaAlloc(sectors << 11);
                FieldClearWords(buffer, sectors << 11);
                sysLzExpand(buffer, packed->data);
            } else {
                buffer = FieldArenaAlloc(sectors << 11);
                njMemCopySQ(buffer, data, (sectors << 11) >> 5);
            }
            FieldHeapFree(file);
            gFieldMapData = buffer;
            gFieldMapVersion = ((s32 *) buffer)[1];
            gFieldTexFileSize = ((s32 *) buffer)[0x100 / 4];
            gFieldObjArenaFileSize = ((s32 *) buffer)[0xF0 / 4];
            gFieldObjKeptFileSize = ((s32 *) buffer)[0xF4 / 4];
            gFieldTenantArenaFileSize = ((s32 *) buffer)[0xF8 / 4];
            gFieldTenantKeptFileSize = ((s32 *) buffer)[0xFC / 4];
            gFieldTimeOfDayFileSize = ((s32 *) buffer)[0x108 / 4];
            gFldBgFileSize = ((s32 *) buffer)[0x110 / 4];
            FieldReadFree(handle);
            D_00239531 = 0;
            gFieldMapStep++;
            break;
    case 3:
            handle = gFieldMapReads[1];
            if (FieldReadState(handle) != 2) {
                break;
            }
            if (FieldReadSectors(handle) != 0) {
                u8 *extra = FieldReadData(handle);
                TexChunksLoadFree(extra, gFieldTexFileSize);
                FieldHeapFree(extra);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
            break;
    case 4:
            if (gFieldCacheState != 0 && map == gFieldCacheMap) {
                buffer = FieldArenaAlloc(gFieldCacheSize);
                gFieldObjArenaFile = buffer;
                sectors = ((gFieldCacheSize - 1) >> 11) + 1;
                (*(void (**)(void *, void *, s32)) njMemCopySQSlot)(buffer, gFieldCache, (sectors << 11) >> 5);
                sectors = ((gFieldCacheSwapSize - 1) >> 11) + 1;
                (*(void (**)(void *, void *, s32)) njMemCopySQSlot)(gFieldCache, gFieldCacheSwap, (sectors << 11) >> 5);
                gFieldCacheSize = gFieldCacheSwapSize;
                FieldHeapFree(gFieldCacheSwap);
                gFieldChunkList = gFieldWorkBuffer;
                FileChunk8List(gFieldObjArenaFile, gFieldObjArenaFileSize, gFieldChunkList);
                FieldMapPoolSetup(&gFldModelPool, gFieldChunkList);
                gFieldCacheMap = gFieldMap;
                gFieldMapStep++;
                break;
            }
            handle = gFieldMapReads[2];
            if (FieldReadState(handle) != 2) {
                break;
            }
            sectors = FieldReadSectors(handle);
            if (sectors != 0) {
                data = FieldReadData(handle);
                file = data;
                packed = (PackedFile *) data;
                if (packed->magic == PACKED_MAGIC) {
                    sectors = ((packed->size - 1) >> 11) + 1;
                    buffer = FieldArenaAlloc(sectors << 11);
                    FieldClearWords(buffer, sectors << 11);
                    sysLzExpand(buffer, packed->data);
                } else {
                    buffer = FieldArenaAlloc(sectors << 11);
                    njMemCopySQ(buffer, data, (sectors << 11) >> 5);
                }
                FieldHeapFree(file);
                gFieldObjArenaFile = buffer;
                gFieldChunkList = gFieldWorkBuffer;
                FileChunkParse(buffer, gFieldObjArenaFileSize, gFieldChunkList);
                FieldMapPoolSetup(&gFldModelPool, gFieldChunkList);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
            break;
    case 5:
            handle = gFieldMapReads[3];
            if (FieldReadState(handle) != 2) {
                break;
            }
            sectors = FieldReadSectors(handle);
            if (sectors != 0) {
                data = FieldReadData(handle);
                file = data;
                packed = (PackedFile *) data;
                if (packed->magic == PACKED_MAGIC) {
                    sectors = ((packed->size - 1) >> 11) + 1;
                    buffer = FieldArenaAlloc(sectors << 11);
                    FieldClearWords(buffer, sectors << 11);
                    sysLzExpand(buffer, packed->data);
                } else {
                    buffer = FieldArenaAlloc(sectors << 11);
                    njMemCopySQ(buffer, data, (sectors << 11) >> 5);
                }
                FieldHeapFree(file);
                gFieldTenantArenaFile = buffer;
                gFieldChunkList = gFieldWorkBuffer;
                FileChunkParse(buffer, gFieldTenantArenaFileSize, gFieldChunkList);
                FieldMapPoolSetup(&gFieldMapModelPool, gFieldChunkList);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
            break;
    case 6:
            handle = gFieldMapReads[4];
            if (FieldReadState(handle) != 2) {
                break;
            }
            if (FieldReadSectors(handle) != 0) {
                buffer = FieldReadData(handle);
                packed = (PackedFile *) buffer;
                if (packed->magic == PACKED_MAGIC) {
                    sectors = ((packed->size - 1) >> 11) + 1;
                    buffer = FieldHeapAlloc(sectors << 11);
                    FieldClearWords(buffer, sectors << 11);
                    sysLzExpand(buffer, packed->data);
                    FieldHeapFree(packed);
                }
                gFieldObjKeptFile = buffer;
                gFieldChunkList = gFieldWorkBuffer;
                FileChunkParse(buffer, gFieldObjKeptFileSize, gFieldChunkList);
                MdlPoolSelect(&gFldModelPool);
                FieldMapChunksSetup(gFieldChunkList);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
            break;
    case 7:
            handle = gFieldMapReads[5];
            if (FieldReadState(handle) != 2) {
                break;
            }
            if (FieldReadSectors(handle) != 0) {
                buffer = FieldReadData(handle);
                packed = (PackedFile *) buffer;
                if (packed->magic == PACKED_MAGIC) {
                    sectors = ((packed->size - 1) >> 11) + 1;
                    buffer = FieldHeapAlloc(sectors << 11);
                    FieldClearWords(buffer, sectors << 11);
                    sysLzExpand(buffer, packed->data);
                    FieldHeapFree(packed);
                }
                gFieldTenantKeptFile = buffer;
                gFieldChunkList = gFieldWorkBuffer;
                FileChunkParse(buffer, gFieldTenantKeptFileSize, gFieldChunkList);
                MdlPoolSelect(&gFieldMapModelPool);
                FieldMapChunksSetup(gFieldChunkList);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
            break;
    case 8:
            handle = gFieldMapReads[6];
            if (FieldReadState(handle) != 2) {
                break;
            }
            if (FieldReadSectors(handle) != 0) {
                u8 *extra = FieldReadData(handle);
                SndBankFlush(extra);
                FieldHeapFree(extra);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
    case 9:
            FieldMapSetup();
            gFieldMapStep++;
            break;
    }
    if (gFieldMapStep == 10) {
        D_00239531 = 0;
        gFieldMapStep = 0;
        return 1;
    }
    return 0;
}

void FieldMapResetup(void) {
    FieldMapSetup();
}

s32 FieldMapPoolSetup(void *context, s32 *list) {
    FieldChunk *chunk = (FieldChunk *) (list + 1);
    void *texlist = NULL;
    s32 textures;
    MapPoolModel *model;
    FieldChunk *end;

    MdlPoolSelect(context);
    end = chunk + list[0];
    textures = 0;
    while (chunk < end) {
        if (chunk->tag == 0x48444443) {
            chunk++;
        } else if (chunk->tag == 0x4C584947) {
            void *data = chunk->data;
            chunk++;
            textures = TexListCreate(data);
            texlist = data;
        } else if (chunk->tag == 0x4D434A4E) {
            void *data = chunk->data;
            chunk++;
            model = MdlPoolAddModel(data, textures);
            textures = 0;
            model->texlist = texlist;
            texlist = NULL;
        } else if (chunk->tag == 0x5F53434D) {
            u16 *motion = chunk->data;
            if (*motion == 0) {
                model->motion = NULL;
            } else {
                model->motion = motion;
            }
            chunk++;
        } else if (chunk->tag == 0x44485047) {
            break;
        }
    }
    MdlFileLoadTracks(chunk, end);
    return 0;
}

/* Reads a scene's tracks and their lines from its chunks. */
s32 MdlFileLoadTracks(FieldChunk *c, FieldChunk *end) {
    Track *track;
    s32 n;
    s32 i;
    u8 *times;

    while (c->tag != TAG_HEAD) {
        c++;
    }
    while (c < end) {
        if (c->tag == TAG_HEAD) {
            if (*(s32 *)c->data > 0) {
                break;
            }
            c++;
        } else if (c->tag == TAG_TRACK) {
            u8 *p = c->data;
            u8 id;
            u8 name;

            i = 0;
            n = 0;
            id = *p++;
            name = *p++;
            times = p;
            if (id & 0x80) {
                Model *m;

                track = 0;
                m = PartyGetMemberById(id & 0x7F);
                if (m != 0) {
                    n = 0x10;
                    track = m->model->track;
                }
            } else {
                track = MdlPoolGetModel();
                if (name != 0) {
                    track->lines = MdlPoolAllocQwords(name);
                }
            }
            c++;
        } else if (c->tag == TAG_LINE) {
            Line *l;
            void *data;
            u8 t;

            data = c->data;
            t = times[i];
            i++;
            l = 0;
            if (track != 0) {
                l = &track->lines[n];
                n++;
                l->frame = t;
                l->unk4 = data;
                l->unk8 = 0;
                l->unkC = 0;
            }
            c++;
            if (c->tag == TAG_NAME) {
                data = c->data;
                if (l != 0) {
                    l->unk8 = data;
                }
                c++;
            }
            if (l != 0) {
                l++;
                l->frame = 0;
                l->unk4 = 0;
            }
        } else if (c->tag == TAG_END) {
            c++;
        }
    }
}

/* Gives each track of a scene the longest of the names used for it. */
void FieldMapChunksSetup(FieldChunkList *d) {
    s32 max;
    FieldChunk *c;
    FieldChunk *end;
    u8 *len;
    s32 i;

    c = d->chunks;
    end = c + d->count;
    len = (*(u8 *(**)(s32))memAllocSlot)(0x400);
    {
        u8 *p = len + 0xFF;

        for (i = 0xFF; i >= 0; i--) {
            *p-- = 0;
        }
    }
    while (c < end) {
        if (c->tag == 0x48444443) {
            c++;
        }
        if (c->tag == 0x44485047) {
            c++;
        }
        if (c->tag == 0x4D444D4E) {
            c++;
        }
        if (c->tag == 0x4D53534E) {
            c++;
        }
        if (c->tag == 0x544D4147) {
            c++;
        }
        if (c->tag == 0x4C58494D) {
            u8 *p = c->data;
            s32 id = p[0];
            s32 name = p[1];

            if (max < id) {
                max = id;
            }
            if (len[id] < name) {
                len[id] = name;
            }
            c++;
        }
    }
    if (max >= 0) {
        for (i = 0; i <= max; i++) {
            if (!(i & 0x80)) {
                Track *t = MdlPoolGetModel(i);

                if (t != 0) {
                    if (len[i] != 0) {
                        t->name = MdlPoolAllocQwords(len[i]);
                    } else {
                        t->name = 0;
                    }
                }
            }
        }
    }
    memFree(len);
}

void FieldMapKeptTablesLoad(s32 arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s1_2;
    if (arg0 <= 0) {
        return;
    }
    temp_s1 = gFieldTenantKeptFile;
    gFieldKeptTablesChunk = arg0;
    if (temp_s1 != 0) {
        temp_s0 = gFieldTenantKeptFileSize;
        MdlPoolSelect(&gFieldMapModelPool);
        MdlFileLoadTables(arg0, temp_s1, temp_s0, 1);
    }
    temp_s1_2 = (temp_s1 = gFieldObjKeptFile);
    if (temp_s1_2 != 0) {
        temp_s0_2 = gFieldObjKeptFileSize;
        MdlPoolSelect(&gFldModelPool);
        MdlFileLoadTables(arg0, temp_s1_2, temp_s0_2, 0);
    }
}
