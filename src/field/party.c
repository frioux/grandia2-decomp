/*
 * The party's models: placing and animating them, loading their model, motion
 * and texture files, and who is in the party.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_gph.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    Vec position;
    u8 pad14[0x34];
    Vec delta;
} Mover;

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8 pad14[0x34];
    f32 unk48;
    f32 unk4C;
    f32 unk50;
} S20A648_arg0;

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4[0x30];
} SlotData;

typedef struct {
    s32 used;
    SlotData data;
} Slot;

typedef struct {
    s32 count;
    Slot slots[1];
} SlotList;

/* one word and three floats: stores of the two kinds may pass each other */
typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} AnimMotion;

typedef struct {
    u8 pad0[0x100];
    AnimMotion motion;
} AnimBlock;

typedef struct {
    u8 pad0[0xC];
    AnimBlock *block;
    AnimMotion *motion;
} Animation;

typedef struct {
    u8 pad0[0x3C];
    Animation *animation;
} Model;

typedef struct {
    u8 pad0[0x24];
    Model *model;
} PartySlot;

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    u8 *unk4;
    u8 *unk8;
    u8 *unkC;
    u8 *unk10;
    u8 *unk14;
    u8 *unk18;
} ModelArena;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x30];
} ModelPool;

typedef struct {
    u8 pad0[0x44];
    void *unk44;
} Party;

typedef struct {
    s32 unk0;
    u8 pad4[0x34];
} TrailSlot;

typedef struct {
    s32 count;
    TrailSlot slots[16];
} TrailTable;

typedef struct {
    s8 kind;
    s8 used;
    u8 pad2[0x1A];
} Entry;

typedef struct {
    u8 pad0[0x24];
    void *unk24;
} S20BAA8_temp_v0;

typedef struct {
    u32 tag;
    void *data;
    s32 unk8;
} S20BCE8Chunk;

typedef struct {
    s32 count;
    S20BCE8Chunk chunks[1];
} S20BCE8File;

typedef struct {
    s32 id;
    void *model;
    void *unk8;
    void *unkC;
} S20BCE8Part;

typedef struct {
    u8 pad0[0xC];
    S20BCE8Part *parts;
    void *unk10;
    s16 *motion;
    void *texture;
} S20BCE8Object;

typedef struct {
    u8 pad0[0x1C];
} S248584;

typedef struct {
    u8 pad0[0x48];
} S239F20;

typedef struct {
    s32 magic;
    void *data;
    s32 pad;
} Chunk;

typedef struct {
    s32 count;
    Chunk chunks[1];
} ChunkList;

typedef struct {
    s32 id;
    void *data;
    s32 unk8;
    s32 unkC;
} MotionSlot;

typedef struct {
    u8 pad0[8];
    s32 flags;
    MotionSlot *motions;
    void *unk10;
    s16 *unk14;
    void *textures;
    u8 pad1C[0x38];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    f32 unk60;
} Model2;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x2A];
} Member;

typedef struct {
    s32 textures;
    s32 model;
} FileIds;

typedef struct {
    u8 pad0[2];
    s16 count;
} Party2;

typedef struct {
    u8 pad0[0x524];
    u8 members;
} Save;

typedef struct  {
    u8 pad0[2];
    s16 id;
    u8 pad4[0x20];
    u8 *image;
    u8 pad28[8];
    s32 *flags;
} S20C830Data;

typedef struct  {
    s32 used;
    S20C830Data data;
} S20C830Slot;

typedef struct  {
    s32 count;
    S20C830Slot slots[1];
} S20C830List;

typedef struct  {
    u8 bytes[0x80];
} S20C830Image;

typedef struct  {
    u8 pad0[2];
    s16 count;
    S20C830Data *order[4];
    S20C830Data *display[6];
} S20C830Party;

typedef struct {
    u8 pad0[8];
    u16 flags;
} Shown;

typedef struct {
    u8 pad0[2];
    s16 id;
} PartyMember;

typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0xC];
    s32 unk18;
} Animation2;

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad14[0x28];
    Animation2 *animation;
    u8 pad40[0x24];
    s32 buffer;
} Model3;

typedef struct {
    u8 pad0[0x24];
    Model3 *model;
} Slot2;

typedef struct {
    u8 data[0x48];
} Area;

typedef struct {
    s8 kind;
    s8 used;
    u8 pad2;
    s8 count;
    u8 pad4[0x18];
} Entry2;

typedef struct {
    u8 pad0[8];
    Vec position;
} PartyModel;

typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4[0x20];
    PartyModel *model;
} Member2;

typedef struct {
    u8 pad0[2];
    s16 count;
    Member2 *members[16];
    s32 unk44;
} Party3;

typedef struct {
    u8 pad0[2];
    u16 count;
    s32 members[4];
} Party4;

typedef struct {
    u8 pad0[2];
    s16 id;
} Member3;

typedef struct {
    s32 used;
    u8 pad4[2];
    s16 id;
    u8 pad8[0x30];
} Slot3;

typedef struct {
    s32 count;
    Slot3 slots[1];
} SlotList2;

typedef struct {
    u8 data[0x34];
} Fixed;

typedef struct {
    u8 pad0[0x24];
    void *unk24;
} S20D2D8_temp_v0;

typedef struct {
    u8 pad0[0x3C];
    void *unk3C;
    u8 pad40[0x24];
    s32 unk64;
} S20D320_temp_s0;

typedef struct {
    u8 pad0[8];
    void *model;
} Placed;

typedef struct {
    u8 pad0[8];
    void *data;
} Item;

typedef struct {
    u8 pad0[4];
    s32 used;
    void *data;
} Entry3;

extern Motion *ChrModelGetMotion(Animated *, s16);
extern TrailTable *gFieldPartyModels;
extern ModelArena gFieldPartyModelSlots[];
extern ModelPool gFieldPartyModelPools[];
extern Party gParty;
extern u8 *gPartyTrailBuffer;
extern u8 *gFieldPartyModelBuffer;
extern u8 *gFieldPartyModelBufferEnd;
extern u8 *gFieldPartyTexBuffer;
extern void *FieldStaticAlloc32(s32);
extern void ChrTrailReset(void *, s32);
extern s32 MdlPoolSelect(ModelPool *);
extern s32 MdlPoolLayout(u8 *, u8 *);
extern s32 gFieldPartyTexSize;
extern s32 FieldAfsOpenRetry(s32, s32);
extern void FieldAfsReadStart(s32, s32, s32);
extern s32 FieldAfsGetState(s32);
extern s32 TexChunksLoadFree(s32, s32);
extern S248584 gFieldPartyModelArenas[];
extern S20BCE8File *gFieldPartyChunks;
extern void *FieldArenaAlloc32(S248584 *, s32);
extern void FileChunkParse(void *, s32, S20BCE8File *);
extern u32 *MdlPoolAllocQwords(s32);
extern S20BCE8Object *MdlPoolAddModel(void *, s32);
extern s32 TexListCreate(void *);
extern s32 SndLoadCommonBank();
extern s32 SndLoadFieldBank();
extern s32 ScriptFlagTestBit();
extern void FieldAfsLoadPartitionRetry(s32, char *, u8 *, s32);
extern Model2 *ChrModelCreate(Model2 *);
extern s32 gFieldDataDir;
extern s32 gFieldPartyFileNames;
extern s32 D_248700;
extern ChunkList *gFieldWorkBuffer;
extern ModelPool gFieldPartyExtraModelPools[2];
extern FileIds gFieldPartyExtraFileIds[2];
extern Member gFieldPartyExtraActors[2];
extern void *gFieldPartyExtraTexDataList[2];
extern s32 gFieldPartyExtraTexSizes[2];
extern s32 FieldGdFsOpen(s32, s32);
extern s32 FieldGdFsRead(s32, s32, void *);
extern void *FieldHeapAlloc(s32);
extern s32 PartyMemberInit(Member *, Model2 *);
extern Save *gSaveData;
extern s32 gFieldPartyLoadStarted;
extern s32 gFieldPartyLoadIndex;
extern s32 gFieldPartyLoadPhase;
extern void *gShadowModel;
extern s32 gShadowMode;
extern char gFieldPartyExtraArchiveName[];
extern void TexChunksLoad(s32, s32);
extern S20C830Data D_248438[6];
extern S20C830Image D_248138[6];
extern s32 gPartyOrderKeys[];
extern s32 MdlPoolGetModel(s32);
extern s16 PartyGetCount(void);
extern void *PartyMemberGet(s32);
extern s32 D_0023A88C;
extern Vec *ChrTrailGet(s32, s32);
extern Fixed gFieldPartyExtraMembers[];
extern s32 MdlPoolResetData();
extern s32 gFieldPartyExtraModelPool;
extern s32 gFieldMapModelPool;
extern s32 gFieldPartyExtraTexData;
extern s32 gFieldPartyExtraTexSize;

s32 FieldPartyModelAdd(s32 id);
s32 PartyHasMember(s32 id);
s32 PartyAddMember(s32 id);
s32 FieldPartyRemove(s32 id);
void *PartyGetMemberById(s32 id);

s32 PartyTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirParty(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirParty(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirParty(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirParty(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirParty(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirParty(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointParty(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointParty(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWParty(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleParty(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidParty(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddParty(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubParty(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulParty(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Party(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyParty(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterParty(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeParty(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossParty(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotParty(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisParty(f32 *in, f32 *out) {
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

void ObjMoveToRoster(Mover *mover, Vec *to) {
    MoveTo(mover, to->x, to->y, to->z);
}

void ObjMoveToXYZRoster(S20A648_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 temp_f1;
    f32 new_var; /* matching quirk */
    f32 temp_f2;
    temp_f1 = fparg0 - (arg0->unk8);
    new_var = arg0->unkC;
    temp_f2 = arg0->unk10;
    arg0->unk50 = (f32) (fparg2 - temp_f2);
    arg0->unk8 = fparg0;
    arg0->unk48 = temp_f1;
    arg0->unk4C = (f32) (fparg1 - new_var);
    arg0->unkC = fparg1;
    arg0->unk10 = fparg2;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationRoster(FieldObj *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjSetRotationXYZRoster(FieldObj *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleRoster(FieldObj *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ObjSetScaleRoster(FieldObj *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ObjSetScaleXYZRoster(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ObjGetPositionRoster(FieldObj *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ObjGetPositionXYZRoster(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationRoster(FieldObj *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetRotationXYZRoster(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleRoster(FieldObj *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ObjGetScaleRoster(FieldObj *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ObjGetScaleXYZRoster(FieldObj *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ObjTranslateRoster(FieldObj *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ObjTranslateXYZRoster(FieldObj *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitRoster(FieldObj *object, f32 *center, f32 *degrees) {
    FieldVec4 offset;

    offset.x = object->pos[0] - center[0];
    offset.y = object->pos[1] - center[1];
    offset.z = object->pos[2] - center[2];
    offset.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(degrees[0] * 65536.0 / 360.0), (s32)(degrees[1] * 65536.0 / 360.0),
                (s32)(degrees[2] * 65536.0 / 360.0));
    MtxTransformFull(&offset, &offset);
    object->pos[0] = offset.x + center[0];
    object->pos[1] = offset.y + center[1];
    object->pos[2] = offset.z + center[2];
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjScaleByRoster(FieldObj *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ObjScaleByXYZRoster(FieldObj *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetAlphaRoster(FieldObj2 *object, s8 alpha) {
    object->alpha = alpha;
}

void ChrObjGetAlphaRoster(FieldObj2 *object, s32 *alpha) {
    *alpha = object->alpha;
}

void ChrObjSetPositionRoster(FieldObj2 *object, f32 *pos) {
    object->pos[0] = pos[0];
    object->pos[1] = pos[1];
    object->pos[2] = pos[2];
}

void ChrObjSetPositionXYZRoster(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ChrObjSetRotationRoster(FieldObj2 *object, f32 *degrees) {
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ChrObjSetRotationXYZRoster(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->ang[0] = x * 65536.0 / 360.0;
    object->ang[1] = y * 65536.0 / 360.0;
    object->ang[2] = z * 65536.0 / 360.0;
}

void ChrObjSetAngleRoster(FieldObj2 *object, s32 *angle) {
    object->ang[0] = angle[0];
    object->ang[1] = angle[1];
    object->ang[2] = angle[2];
}

void ChrObjSetScaleRoster(FieldObj2 *object, f32 *scale) {
    object->scl[0] = scale[0];
    object->scl[1] = scale[1];
    object->scl[2] = scale[2];
}

void ChrObjSetScaleXYZRoster(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] = x;
    object->scl[1] = y;
    object->scl[2] = z;
}

void ChrObjGetPositionRoster(FieldObj2 *object, f32 *pos) {
    pos[0] = object->pos[0];
    pos[1] = object->pos[1];
    pos[2] = object->pos[2];
}

void ChrObjGetPositionXYZRoster(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->pos[0];
    *y = object->pos[1];
    *z = object->pos[2];
}

/* The node's angles in degrees. */
void ChrObjGetRotationRoster(FieldObj2 *object, f32 *degrees) {
    degrees[0] = object->ang[0] * 360.0 / 65536.0;
    degrees[1] = object->ang[1] * 360.0 / 65536.0;
    degrees[2] = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetRotationXYZRoster(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->ang[0] * 360.0 / 65536.0;
    *y = object->ang[1] * 360.0 / 65536.0;
    *z = object->ang[2] * 360.0 / 65536.0;
}

void ChrObjGetAngleRoster(FieldObj2 *object, s32 *angle) {
    angle[0] = object->ang[0];
    angle[1] = object->ang[1];
    angle[2] = object->ang[2];
}

void ChrObjGetScaleRoster(FieldObj2 *object, f32 *scale) {
    scale[0] = object->scl[0];
    scale[1] = object->scl[1];
    scale[2] = object->scl[2];
}

void ChrObjGetScaleXYZRoster(FieldObj2 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->scl[0];
    *y = object->scl[1];
    *z = object->scl[2];
}

void ChrObjTranslateRoster(FieldObj2 *object, f32 *by) {
    object->pos[0] += by[0];
    object->pos[1] += by[1];
    object->pos[2] += by[2];
}

void ChrObjTranslateXYZRoster(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->pos[0] += x;
    object->pos[1] += y;
    object->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ChrObjOrbitRoster(FieldObj2 *object, f32 *center, f32 *degrees) {
    FieldVec4 offset;

    offset.x = object->pos[0] - center[0];
    offset.y = object->pos[1] - center[1];
    offset.z = object->pos[2] - center[2];
    offset.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(degrees[0] * 65536.0 / 360.0), (s32)(degrees[1] * 65536.0 / 360.0),
                (s32)(degrees[2] * 65536.0 / 360.0));
    MtxTransformFull(&offset, &offset);
    object->pos[0] = offset.x + center[0];
    object->pos[1] = offset.y + center[1];
    object->pos[2] = offset.z + center[2];
    object->ang[0] = degrees[0] * 65536.0 / 360.0;
    object->ang[1] = degrees[1] * 65536.0 / 360.0;
    object->ang[2] = degrees[2] * 65536.0 / 360.0;
}

void ChrObjScaleByRoster(FieldObj2 *object, f32 *by) {
    object->scl[0] *= by[0];
    object->scl[1] *= by[1];
    object->scl[2] *= by[2];
}

void ChrObjScaleByXYZRoster(FieldObj2 *object, f32 x, f32 y, f32 z) {
    object->scl[0] *= x;
    object->scl[1] *= y;
    object->scl[2] *= z;
}

void ChrObjSetMotionRoster(FieldObj2 *object, s16 motion, f32 frame) {
    object->motion = motion;
    object->frame = frame;
}

void ChrObjSetMotionNumberRoster(FieldObj2 *object, s16 motion) {
    object->motion = motion;
}

f32 ChrObjGetMotionFrameRoster(FieldObj2 *object) {
    return object->frame;
}

void ChrObjSetMotionFrameRoster(FieldObj2 *object, f32 frame) {
    object->frame = frame;
}

/* holds the motion on its last frame */
void ChrObjMotionHoldEndRoster(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion != NULL) {
        if (object->flags & FIELD_MOTION_LOOP) {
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

f32 ChrObjMotionLastFrameRoster(FieldObj2 *object) {
    ChrMotion *motion = ChrModelGetMotion(object, object->motion);

    if (motion == NULL) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ChrObjSetFlagsRoster(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->flags |= flags;
    } else {
        object->flags &= ~flags;
    }
}

void ChrObjSetFlags2Roster(FieldObj2 *object, s32 flags, s32 on) {
    if (on != 0) {
        object->motion |= flags;
    } else {
        object->motion &= ~flags;
    }
}

void *FieldPartyShownAlloc(void) {
    s32 i;

    for (i = 0; i < (*(SlotList * *) &gFieldPartyModels)->count; i++) {
        if ((*(SlotList * *) &gFieldPartyModels)->slots[i].used == 0) {
            (*(SlotList * *) &gFieldPartyModels)->slots[i].used = 1;
            return &(*(SlotList * *) &gFieldPartyModels)->slots[i].data;
        }
    }
    return 0;
}

s32 FieldPartyShownFree(s32 id) {
    SlotList *list = (*(SlotList * *) &gFieldPartyModels);
    s32 i;
    s32 count;

    count = list->count;
    for (i = 0; i < count; i++) {
        if (list->slots[i].data.id == id) {
            list->slots[i].used = 0;
            return 1;
        }
    }
    return 0;
}

void FieldPartyShownFreeData(u8 *p) {
    *(s32 *)(p + -0x4) = 0;
}

void FieldPartyMotionsReset(void) {
    s32 i;

    for (i = 1; i < 10; i++) {
        PartySlot *slot = PartyGetMemberById(i);

        if (slot != NULL) {
            Animation *animation = slot->model->animation;
            AnimMotion *motion = &animation->block->motion;

            motion->unk0 = 0;
            motion->unk4 = 0;
            motion->unk8 = 0;
            motion->unkC = 0;
            motion = animation->motion;
            motion->unk0 = 0;
            motion->unk4 = 0;
            motion->unk8 = 0;
            motion->unkC = 0;
        }
    }
}

void FieldPartyModelsMemInit(void) {
    ModelArena *e;
    u8 *buf;
    s32 i;
    gFieldPartyModels = FieldStaticAlloc32(0x800);
    gFieldPartyModels->count = 16;
    for (i = 0; i < 16; i++) {
        gFieldPartyModels->slots[i].unk0 = 0;
    }
    buf = FieldStaticAlloc32(0xB3C00);
    gFieldPartyModelBuffer = buf;
    e = gFieldPartyModelSlots;
    e->unk0 = 0;
    e->unk4 = buf;
    e->unk8 = buf;
    buf += 0x24000;
    e->unk1 = 0;
    e->unkC = buf;
    e->unk10 = buf;
    e->unk14 = buf;
    buf += 0x4000;
    e->unk2 = 0;
    e->unk18 = buf;
    e->unk3 = 0;
    e++;
    e->unk4 = buf;
    e->unk8 = buf;
    buf += 0x24000;
    e->unkC = buf;
    e->unk10 = buf;
    e->unk14 = buf;
    buf += 0x4000;
    e->unk1 = 0;
    e->unk18 = buf;
    e->unk2 = 0;
    e->unk3 = 0;
    e->unk0 = 0;
    for (i = 2; i < 5; i++) {
        gFieldPartyModelSlots[i].unk4 = buf;
        gFieldPartyModelSlots[i].unk8 = buf;
        buf += 0x1D400;
        gFieldPartyModelSlots[i].unk0 = 0;
        gFieldPartyModelSlots[i].unkC = buf;
        gFieldPartyModelSlots[i].unk10 = buf;
        gFieldPartyModelSlots[i].unk14 = buf;
        buf += 0x4000;
        gFieldPartyModelSlots[i].unk1 = 0;
        gFieldPartyModelSlots[i].unk3 = 0;
        gFieldPartyModelSlots[i].unk18 = buf;
    }
    gFieldPartyModelBufferEnd = gFieldPartyModelBuffer + 0xB3C00;
    gPartyTrailBuffer = FieldStaticAlloc32(0x2600);
    ChrTrailReset(gPartyTrailBuffer, 300);
    gParty.unk44 = gPartyTrailBuffer;
    for (i = 0; i < 5; i++) {
        ModelArena *e = &gFieldPartyModelSlots[i];
        ModelPool *pool = &gFieldPartyModelPools[i];
        pool->unk0 = 2;
        pool->unk4 = 4;
        pool->unk8 = 0x50;
        pool->unkC = 0x50;
        pool->unk10 = 0x64;
        pool->unk14 = 0xA;
        MdlPoolSelect(pool);
        MdlPoolLayout(e->unk10, e->unk18);
    }
    gFieldPartyTexBuffer = FieldStaticAlloc32(0x22000);
}

void FieldPartyModelRelease(s32 arg0) {
    s32 *var_a0;
    S20BAA8_temp_v0 *temp_v0;
    temp_v0 = PartyGetMemberById(arg0);
    if (temp_v0 != 0) {
        njReleaseTexture(*((s32 *) (((u8 *) (temp_v0->unk24)) + 0x64)));
        var_a0 = (s32 *)((Entry *) &gFieldPartyModelSlots);
        do {
            if (((*((s8 *) (((u8 *) var_a0) + 1))) != 0) && ((*((s8 *) (((u8 *) var_a0) + 0))) == arg0)) {
                *((s32 *) (((u8 *) var_a0) + 8)) = (s32) (*((s32 *) (((u8 *) var_a0) + 4)));
                *((s32 *) (((u8 *) var_a0) + 0x14)) = (s32) (*((s32 *) (((u8 *) var_a0) + 0x10)));
                *((s8 *) (((u8 *) var_a0) + 1)) = 0;
                *((s8 *) (((u8 *) var_a0) + 2)) = 0;
                *((s8 *) (((u8 *) var_a0) + 0)) = 0;
                *((s8 *) (((u8 *) var_a0) + 3)) = 0;
            }
            var_a0 += 7;
        }
        while (((s32) var_a0) < ((s32) ((s8 *)((Entry *) &gFieldPartyModelSlots) + 0x8C)));
    }
}

s32 FieldPartyModelSlotFind(s32 kind) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (((Entry *) &gFieldPartyModelSlots)[i].used != 0 && ((Entry *) &gFieldPartyModelSlots)[i].kind == kind) {
            return i;
        }
    }
    return -1;
}

s32 FieldPartyModelSlotChoose(s32 kind) {
    s32 i;

    if (kind == 1) {
        return 0;
    }
    if (kind == 2) {
        return 1;
    }
    for (i = 2; i < 5; i++) {
        if (((Entry *) &gFieldPartyModelSlots)[i].used != 1) {
            return i;
        }
    }
    return -1;
}

/* not this file's string: it lies past others that stay with the disc */
extern char gFieldPartyFileSuffix[];

void FieldPartyTexLoad(s32 keep, s32 unused1, s32 unused2) {
    s32 unused[4];
    s32 file;
    s32 sectors;
    int new_var; /* matching quirk */
    s32 size;
    s32 buffer;
    void (*close)(s32);
    file = FieldAfsOpenRetry(0x82, 1);
    new_var = 0;
    sectors = (*((s32 (**)(s32)) afsGetSectorsSlot))(file);
    if (keep != new_var) {
  do { } while (new_var);
        size = sectors << 11;
        do {
            buffer = (*(s32 *) &gFieldPartyTexBuffer);
            gFieldPartyTexSize = size;
        }
        while (new_var);
    } else {
        size = sectors << 11;
        buffer = memAlloc(size);
    }
    FieldAfsReadStart(file, sectors, buffer);
    while (FieldAfsGetState(file) != 3) {
    }
    (*((void (**)(s32)) afsCloseSlot))(file);
    if (keep == new_var) {
        keep = TexChunksLoadFree(buffer, size);
        ((void (*)(s32)) (*(void **) 0x101798))(buffer);
    }
}

S20BCE8Object *FieldPartyModelDataLoad(s32 noTexture, s32 unused, s32 index) {
    s32 file;
    s32 sectors;
    void *buffer;
    S20BCE8Chunk *chunk;
    S20BCE8Chunk *end;
    S20BCE8Chunk *next;
    S20BCE8Object *object;
    S20BCE8Part *part;
    void *texture;
    s32 handle;
    s32 i;
    s32 count;
    file = FieldAfsOpenRetry(0x82, 2);
    sectors = afsGetSectors(file);
    buffer = FieldArenaAlloc32(&gFieldPartyModelArenas[index], sectors << 11);
    ((void (*)(s32, s32, void *)) FieldAfsReadStart)(file, sectors, buffer);
    while (FieldAfsGetState(file) != 3) {
    }
    afsClose(file);
    count = 0;
    ((void (*)(S239F20 *)) MdlPoolSelect)(&((S239F20 *) &gFieldPartyModelPools)[index]);
    FileChunkParse(buffer, sectors << 11, gFieldPartyChunks);
    handle = 0;
    next = gFieldPartyChunks->chunks;
    end = next + gFieldPartyChunks->count;
    chunk = next++;
    while (chunk < end) {
        if (chunk->tag == 0x4C584947) {
            texture = chunk->data;
            if (noTexture == 0) {
                handle = TexListCreate(texture);
            }
            chunk = next++;
        }
        if (chunk->tag == 0x4D434A4E) {
            object = MdlPoolAddModel(chunk->data, handle);
            object->texture = texture;
            object->parts = (S20BCE8Part *) MdlPoolAllocQwords(0x20);
            object->unk10 = MdlPoolAllocQwords(0x20);
            handle = 0;
            chunk = next++;
        }
        if (chunk->tag == 0x5F53434D) {
            s16 *motion = chunk->data;
            if ((*motion) == 0) {
                object->motion = 0;
            } else {
                object->motion = motion;
            }
            chunk = next++;
        }
        if (chunk->tag == 0x4D444D4E) {
            part = &object->parts[count];
            part->id = count + 1;
            part->model = chunk->data;
            chunk = next++;
            if (chunk->tag == 0x4D53534E) {
                part->unk8 = chunk->data;
                chunk = next++;
            }
            if (chunk->tag == 0x544D4147) {
                part->unkC = chunk->data;
                chunk = next++;
            }
            part++;
            count++;
            part->id = 0;
            part->model = 0;
            part->unk8 = 0;
        }
    }
    for (i = count; i < 16; i++) {
        part = &object->parts[i];
        part->id = 0xFF;
        part->model = 0;
        part->unk8 = 0;
        part->unkC = 0;
    }
    part = &object->parts[16];
    part->id = 0;
    part->model = 0;
    part->unk8 = 0;
    part->unkC = 0;
    return object;
}

s32 FieldPartyModelLoad(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp[16];
    s32 *temp_a2;
    void *temp_v0;
    temp_v0 = (s32 *) &gFieldPartyModelSlots;
    ;
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 1)) = 1;
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 2)) = (s8) (arg0 & 1);
    temp_a2 = (s32 *) ((arg1 * 4) + ((u8 *) (&gFieldPartyFileNames)));
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 0)) = arg1;
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 3)) = 1;
    strcpy(sp, *temp_a2);
    (*((s32 (**)(void *, s32 *)) strcatSlot))(sp, gFieldPartyFileSuffix);
    gdFsSetDir(gFieldDataDir);
    ((s32 (*)()) FieldAfsLoadPartitionRetry)(0x82, sp, &D_248700, 3);
    if (((arg1 == 3) && (PartyHasMember(2) != 0)) && (ScriptFlagTestBit(0x19, 3, 1) != 0)) {
        SndLoadFieldBank();
    } else {
        SndLoadCommonBank(arg1);
    }
    FieldPartyTexLoad(arg0, arg1, arg2);
    *((s16 *) (((u8 *) ((void * (*)()) ChrModelCreate)(FieldPartyModelDataLoad(arg0, arg1, arg2))) + 2)) = (s16) arg1;
}

void FieldPartyExtraModelsLoad(void) {
    s32 i;
    s32 j;
    s32 motion;
    s32 file;
    s32 sectors;
    s32 size;
    u8 *data;
    Model2 *model;
    Model2 *done;
    MotionSlot *slot;
    s32 texture;
    void *textures;
    void *heap;
    ModelPool *pool;
    Member *member;
    Chunk *chunk;

    (*(ChunkList * *) &gFieldPartyChunks) = gFieldWorkBuffer;
    for (i = 0; i < 2; i++) {
        pool = &gFieldPartyExtraModelPools[i];
        MdlPoolSelect(pool);
        pool->unk0 = 2;
        pool->unk4 = 4;
        pool->unk8 = 50;
        pool->unkC = 50;
        pool->unk10 = 0x44;
        pool->unk14 = 5;
        heap = FieldStaticAlloc32(0x2000);
        ((s32 (*)(void *, void *)) MdlPoolLayout)(heap, (u8 *) heap + 0x2000);
        if (i == 1) {
            file = FieldGdFsOpen(gFieldPartyExtraFileIds[1].textures, gFieldDataDir);
            gdFsGetFileSctSize(file, &sectors);
            (*(s32(**)(s32, s32 *)) gdFsGetFileSizeSlot)(file, &size);
            gFieldPartyExtraTexDataList[1] = data = FieldStaticAlloc32(sectors * 2048);
            gFieldPartyExtraTexSizes[1] = size;
            while (FieldGdFsRead(file, sectors, data) != 0) {
            }
            gdFsClose(file);
            ((s32 (*)(void *, s32)) TexChunksLoadFree)(data, size);
        }
        file = FieldGdFsOpen(gFieldPartyExtraFileIds[i].model, gFieldDataDir);
        gdFsGetFileSctSize(file, &sectors);
        (*(s32(**)(s32, s32 *)) gdFsGetFileSizeSlot)(file, &size);
        data = FieldHeapAlloc(sectors * 2048);
        while (FieldGdFsRead(file, sectors, data) != 0) {
        }
        gdFsClose(file);
        ((s32 (*)(void *, s32, ChunkList *)) FileChunkParse)(data, size, (*(ChunkList * *) &gFieldPartyChunks));
        motion = 0;
        texture = 0;
        textures = NULL;
        j = 0;
        while (j < (*(ChunkList * *) &gFieldPartyChunks)->count) {
            chunk = &(*(ChunkList * *) &gFieldPartyChunks)->chunks[j];
            if (chunk->magic == 0x4C584947) {
                textures = chunk->data;
                if (i == 1) {
                    texture = ((s32 (*)(void *, s32)) TexListCreate)(textures, 1);
                }
                j++;
            } else if (chunk->magic == 0x4D434A4E) {
                model = ((Model2 * (*)(void *, s32)) MdlPoolAddModel)(chunk->data, texture);
                if (i == 0) {
                    model->flags = 0;
                }
                model->textures = textures;
                model->motions = ((void * (*)(s32)) MdlPoolAllocQwords)(0x20);
                model->unk10 = ((void * (*)(s32)) MdlPoolAllocQwords)(0x20);
                texture = 0;
                j++;
            } else {
                if (chunk->magic == 0x5F53434D) {
                    if (*(s16 *) chunk->data == 0) {
                        model->unk14 = NULL;
                    } else {
                        model->unk14 = chunk->data;
                    }
                    j++;
                }
                if (chunk->magic == 0x4D444D4E) {
                    model->motions[motion].id = motion + 1;
                    model->motions[motion].data = chunk->data;
                    motion++;
                    model->motions[motion].id = 0;
                    model->motions[motion].data = NULL;
                    j++;
                }
            }
        }
        for (j = motion; j < 16; j++) {
            slot = &model->motions[j];
            slot->id = 0xFF;
            slot->data = NULL;
            slot->unk8 = 0;
            slot->unkC = 0;
        }
        slot = &model->motions[16];
        slot->id = 0;
        slot->data = NULL;
        slot->unk8 = 0;
        slot->unkC = 0;
        done = ChrModelCreate(model);
        member = &gFieldPartyExtraActors[i];
        PartyMemberInit(member, done);
        done->unk54 = 0;
        done->unk58 = 0;
        done->unk5C = 0;
        done->unk60 = 180.0f;
        member->flags &= ~6;
    }
}

/* loads the party's models one a call; 1 when done */
s32 FieldPartyLoadStep(void) {
    if (gFieldPartyLoadStarted == 0) {
        (*(Party2 *) &gParty).count = (gFieldPartyLoadIndex = 0);
        gFieldPartyLoadStarted = 1;
    }
    if ((gSaveData->members >> (7 - gFieldPartyLoadIndex)) & 1) {
        s32 id = gFieldPartyLoadIndex + 1;

        FieldPartyModelAdd(id);
        PartyAddMember(id);
    }
    gFieldPartyLoadIndex++;
    if ((*(Party2 *) &gParty).count >= 4 || gFieldPartyLoadIndex == 8) {
        do {
            gFieldPartyLoadStarted = 0;
        } while (0);
        return 1;
    }
    return 0;
}

s32 FieldPartyLoad(void) {
    s32 file;
    s32 size;
    s32 data;

    (*(s32 *) &gFieldPartyChunks) = (*(s32 *) &gFieldWorkBuffer);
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
        FieldAfsLoadPartitionRetry(0x82, gFieldPartyExtraArchiveName, ((u8 *) &D_248700), 4);
        file = FieldAfsOpenRetry(0x82, 0);
        size = (*(s32 (**)(s32))afsGetSectorsSlot)(file);
        data = memAlloc(size << 11);
        FieldAfsReadStart(file, size, data);
        while (FieldAfsGetState(file) != 3) {
        }
        (*(void (**)(s32))afsCloseSlot)(file);
        TexChunksLoad(data, size << 11);
        (*(void (**)(s32))memFreeSlot)(data);
        gFieldPartyLoadPhase++;
        break;
    case 3:
        file = FieldAfsOpenRetry(0x82, 1);
        size = (*(s32 (**)(s32))afsGetSectorsSlot)(file);
        data = ((s32 (*)(s32)) FieldHeapAlloc)(size << 11);
        FieldAfsReadStart(file, size, data);
        while (FieldAfsGetState(file) != 3) {
        }
        (*(void (**)(s32))afsCloseSlot)(file);
        ((void (*)(s32, s32, s32)) FileChunkParse)(data, size << 11, (*(s32 *) &gFieldPartyChunks));
        gFieldPartyLoadPhase = 0;
        gShadowMode = 2;
        gShadowModel = ((void **) (*(s32 *) &gFieldPartyChunks))[2];
        return 1;
    }
    return 0;
}

void FieldPartyArrange(void) {
    s32 which;
    s32 i;
    s32 j;
    s32 k;
    s32 inserted;
    s32 key;
    S20C830Data *data;
    s16 temp_new;
    *(*(u32 * *) &gShadowModel) &= ~1;
    temp_new = (*(S20C830Party *) &gParty).count;
    if (temp_new >= 2) {
        which = 1;
    }
    if (temp_new == 1) {
        which = 0;
    }
    if (temp_new > 0) {
        for (i = 0; i < 6; i++) {
            D_248138[i] = *((S20C830Image *) (*(S20C830List * *) &gFieldPartyModels)->slots[which].data.image);
            D_248438[i] = (*(S20C830List * *) &gFieldPartyModels)->slots[which].data;
            D_248438[i].image = (u8 *) (&D_248138[i]);
        }
    }
    temp_new = (*(S20C830Party *) &gParty).count;
    for (i = 0; i < temp_new; i++) {
        (*(S20C830List * *) &gFieldPartyModels)->slots[i].data.flags = (*(u32 * *) &gShadowModel);
        key = gPartyOrderKeys[(*(S20C830List * *) &gFieldPartyModels)->slots[i].data.id];
        inserted = 0;
        for (j = 0; j < i; j++) {
            if (key < gPartyOrderKeys[(*(S20C830List * *) &gFieldPartyModels)->slots[j].data.id]) {
                for (k = j; k < i; k++) {
                    (*(S20C830Party *) &gParty).order[k + 1] = (*(S20C830Party *) &gParty).order[k];
                }
                (*(S20C830Party *) &gParty).order[j] = &(*(S20C830List * *) &gFieldPartyModels)->slots[i].data;
                inserted = 1;
            }
        }
        if (!inserted) {
            (*(S20C830Party *) &gParty).order[j] = &(*(S20C830List * *) &gFieldPartyModels)->slots[i].data;
        }
    }
    if (temp_new != 0) {
        for (i = 5; i >= 0; i--) {
            (*(S20C830Party *) &gParty).display[i] = &D_248438[i];
        }
    }
}

s32 FieldPartySlotGetModel(s32 arg0) {
    ((void (*)(void *)) MdlPoolSelect)((arg0 * 0x48) + ((s8 *) &gFieldPartyModelPools));
    return MdlPoolGetModel(0);
}

void FieldPartyModelsRelease(void) {
    s32 *var_s1;
    s32 *var_s2;
    s8 temp_s0;
    var_s1 = (s8 *) &gFieldPartyModelSlots;
    var_s2 = (s32 *) &gFieldPartyModelPools;
    do {
        if (((*((s8 *) (((u8 *) var_s1) + 1))) != 0) && ((*((s8 *) (((u8 *) var_s1) + 3))) == 0)) {
            temp_s0 = *((s8 *) (((u8 *) var_s1) + 0));
            njReleaseTexture(*((s32 *) (((u8 *) (*((void **) (((u8 *) PartyGetMemberById(temp_s0)) + 0x24)))) + 0x64)));
            *((s32 *) (((u8 *) var_s1) + 8)) = (s32) (*((s32 *) (((u8 *) var_s1) + 4)));
            *((s32 *) (((u8 *) var_s1) + 0x14)) = (s32) (*((s32 *) (((u8 *) var_s1) + 0x10)));
            *((s8 *) (((u8 *) var_s1) + 1)) = 0;
            *((s8 *) (((u8 *) var_s1) + 0)) = 0;
            *((s8 *) (((u8 *) var_s1) + 3)) = 0;
            ((void (*)(s32 *)) MdlPoolSelect)(var_s2);
            FieldPartyShownFree(temp_s0);
            ((void (*)(s32, s32)) MdlPoolLayout)(*((s32 *) (((u8 *) var_s1) + 0x10)), *((s32 *) (((u8 *) var_s1) + 0x18)));
        }
        var_s1 += 7;
        var_s2 += 18;
    }
    while (((s32) var_s1) < ((s32) (((s8 *) &gFieldPartyModelSlots) + 0x8C)));
}

s32 FieldPartyModelAdd(s32 id) {
    if (FieldPartyModelSlotFind(id) == -1) {
        Shown *shown;
        s32 index = FieldPartyModelSlotChoose(id);

        if (index == -1) {
            return 0;
        }
        shown = FieldPartyShownAlloc();
        ((void (*)(Shown *, s32)) PartyMemberInit)(shown, FieldPartyModelLoad(0, id, index));
        if (index == 0) {
            shown->flags |= 0x800;
        }
    }
    return 1;
}

s32 FieldPartyModelAddDeferred(s32 id) {
    if (FieldPartyModelSlotFind(id) == -1) {
        Shown *shown;
        s32 index = FieldPartyModelSlotChoose(id);

        if (index == -1) {
            return 0;
        }
        shown = FieldPartyShownAlloc();
        ((void (*)(Shown *, s32)) PartyMemberInit)(shown, FieldPartyModelLoad(1, id, index));
        if (index == 0) {
            shown->flags |= 0x800;
        }
    }
    return 1;
}

/* whether the character is in the party */
s32 PartyHasMember(s32 id) {
    s16 count = PartyGetCount();
    s32 i;

    for (i = 0; i < count; i++) {
        PartyMember *member = PartyMemberGet(i);

        if (member != 0 && member->id == id) {
            return 1;
        }
    }
    return 0;
}

/* swaps the party member shown in place of another, keeping its position */
s32 PartySwapMember(s32 from, s32 to) {
    Slot2 *slot = PartyGetMemberById(from);

    if (slot == 0) {
        return 0;
    }
    {
        Model3 *model = slot->model;
        f32 z;
        f32 x;
        f32 y;
        Model3 *next;
        s32 buffer;

        x = model->x;
        y = model->y;
        z = model->z;
        FieldPartyRemove(from);
        FieldPartyModelsRelease();
        PartyAddMember(to);
        ((void (*)(s32, s32)) TexChunksLoadFree)((*(s32 *) &gFieldPartyTexBuffer), gFieldPartyTexSize);
        slot = PartyGetMemberById(to);
        ((void (*)(Area *)) MdlPoolSelect)(&((Area *) &gFieldPartyModelPools)[FieldPartyModelSlotFind(to)]);
        next = slot->model;
        buffer = ((s32 (*)(s32)) TexListCreate)(next->animation->unk18);
        next->buffer = buffer;
        next->animation->unk8 = buffer;
        next->x = x;
        next->y = y;
        next->z = z;
    }
    return 0;
}

s32 PartyAddMember(s32 id) {
    s32 result = PartyHasMember(id);
    s32 index;
    Member2 *member;
    s32 count;
    s32 key;
    s32 i;
    s32 j;
    Vec *at;

    if (result != 0) {
        return result;
    }
    index = FieldPartyModelSlotFind(id);
    if (index == -1) {
        if (FieldPartyModelAdd(id) == 0) {
            return 0;
        }
    } else {
        Entry2 *entry = &((Entry2 *) &gFieldPartyModelSlots)[index];

        if (entry->count == 0) {
            entry->count = 1;
        }
    }
    member = (Member2 *)PartyGetMemberById(id);
    count = (*(Party3 *) &gParty).count;
    if (count >= 4) {
        return 0;
    }
    key = gPartyOrderKeys[member->id];
    for (i = 0; i < count; i++) {
        if (key < gPartyOrderKeys[((Member2 *)PartyMemberGet(i))->id]) {
            for (j = count - 1; j >= i; j--) {
                (*(Party3 *) &gParty).members[j + 1] = (*(Party3 *) &gParty).members[j];
            }
            (*(Party3 *) &gParty).members[i] = member;
            (*(Party3 *) &gParty).count++;
            return 0;
        }
    }
    (*(Party3 *) &gParty).members[count] = member;
    (*(Party3 *) &gParty).count++;
    D_0023A88C = 0;
    at = ChrTrailGet((*(Party3 *) &gParty).unk44, 0);
    {
        PartyModel *model = member->model;

        model->position.x = at->x;
        model->position.y = at->y;
        model->position.z = at->z;
    }
    return 0;
}

/* takes the party member `id` out of the list */
s32 FieldPartyRemove(s32 id) {
    s32 index = FieldPartyModelSlotFind(id);

    if (index != -1) {
        s32 count;
        s32 i;

        Entry2 *entry = &((Entry2 *) &gFieldPartyModelSlots)[index];

        entry->count = 0;
        count = ((s32 (*)(void)) PartyGetCount)();
        for (i = 0; i < count; i++) {
            Member3 *member = ((Member3 * (*)(s32)) PartyMemberGet)(i);

            if (member == 0) {
                break;
            }
            if (member->id == id) {
                s32 j;

                for (j = i; j < count - 1; j++) {
                    (*(Party4 *) &gParty).members[j] = (*(Party4 *) &gParty).members[j + 1];
                }
                (*(Party4 *) &gParty).members[count - 1] = 0;
                (*(Party4 *) &gParty).count--;
            }
        }
        return 0;
    }
    return 0;
}

void *PartyGetMemberById(s32 id) {
    s32 i;

    if (id <= 0) {
        return 0;
    }
    if (id >= 10) {
        return 0;
    }
    if (id >= 8) {
        return &gFieldPartyExtraMembers[id];
    }
    for (i = 0; i < (*(SlotList2 * *) &gFieldPartyModels)->count; i++) {
        if ((*(SlotList2 * *) &gFieldPartyModels)->slots[i].used != 0 && (*(SlotList2 * *) &gFieldPartyModels)->slots[i].id == id) {
            return &(*(SlotList2 * *) &gFieldPartyModels)->slots[i].pad4;
        }
    }
    return 0;
}

void FieldPartyExtraTexRelease(void) {
    S20D2D8_temp_v0 *temp_v0;

    temp_v0 = PartyGetMemberById(9);
    njReleaseTexture((*(s32 *)((u8 *)((temp_v0->unk24)) + 0x64)));
    (*(s32 *)((u8 *)((temp_v0->unk24)) + 0x64)) = 0;
}

void FieldPartyExtraTexReload(void) {
    s32 temp_v0;
    S20D320_temp_s0 *temp_s0;
    ((s32 (*)(s32, s32)) TexChunksLoad)(gFieldPartyExtraTexData, gFieldPartyExtraTexSize);
    temp_s0 = *((void **) (((u8 *) PartyGetMemberById(9)) + 0x24));
    ((void (*)(void *)) MdlPoolSelect)(&gFieldPartyExtraModelPool);
    MdlPoolResetData();
    temp_v0 = ((s32 (*)(s32)) TexListCreate)(*((s32 *) (((u8 *) (temp_s0->unk3C)) + 0x18)));
    *((s32 *) (((u8 *) (temp_s0->unk3C)) + 8)) = temp_v0;
    temp_s0->unk64 = temp_v0;
}

void MapModelLoadTextures(void) {
    s32 i;
    Placed *placed;

    ((void (*)(void *)) MdlPoolSelect)(&gFieldMapModelPool);
    for (i = 0; (placed = ((Placed * (*)(s32)) MdlPoolGetModel)(i)) != NULL; i++) {
        if (placed->model != NULL) {
            (*(void (**)(void *)) njLoadTextureSlot)(placed->model);
        }
    }
}

void MapModelReleaseTextures(void) {
    s32 i;
    Item *item;

    ((void (*)(void *)) MdlPoolSelect)(&gFieldMapModelPool);
    for (i = 0; (item = ((Placed * (*)(s32)) MdlPoolGetModel)(i)) != 0; i++) {
        if (item->data != 0) {
            (*(void (**)(void *)) njReleaseTextureSlot)(item->data);
        }
    }
}

void MapModelFreeTextures(void) {
    s32 i;
    Entry3 *item;

    ((void (*)(void *)) MdlPoolSelect)(&gFieldMapModelPool);
    for (i = 0; (item = (Entry3 *) ((Placed * (*)(s32)) MdlPoolGetModel)(i)) != 0; i++) {
        if (item->data != 0) {
            (*(void (**)(void *)) njReleaseTextureSlot)(item->data);
        }
        item->used = 0;
    }
}
