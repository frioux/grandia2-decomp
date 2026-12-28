/* score 150 */
#include "common.h"

#pragma nosched
struct GphGaObject;
struct GphModel;
struct GphMotion;
struct GphPart;
struct GphPart *func_00216C98(struct GphModel *, s32);
struct GphModel;
struct GphPart;
struct OccCond;
struct OccEntry;
struct GphModel *func_0020DD80();
void OccShakeForward(struct OccEntry *);
typedef f32 FVECTOR[4];
typedef s32 IVECTOR[4];
typedef f32 FMATRIX[4][4];
#include "field_occ.h"

struct GphModel;
typedef struct GphMotion {
    s32 unk0;
    u16 frameCount;
    u8 pad6[2];
    u16 flags;
    u16 unkA;
    u16 partCount;
    u16 playFlags;
} GphMotion;
typedef struct GphMotSlot {
    GphMotion *motion;
    f32 frame;
} GphMotSlot;
typedef struct GphGaObject {
    u8 mode;
    u8 flags;
    u8 clip;
    u8 unk3;
    u8 pad4[4];
    s32 texId;
    u8 *vtxPkt;
    FVECTOR center;
    f32 radius;
    void *deformBuf0;
    f32 unk28;
    void *deformBuf1;
    f32 unk30;
    void *envUv;
    f32 *ambient;
    s32 lightBlock;
    s32 unk40;
    s32 triCount;
    s32 vtxCount;
    u16 *skin;
    void *indices;
    s32 gsPkt;
    s32 mtx;
    void *mtx2;
    FVECTOR *verts;
    void *normals;
    void *uvs;
    void *colors;
    f32 unk70;
    f32 unk74;
    f32 uOffset;
    f32 vOffset;
} GphGaObject;
typedef struct GphPart {
    s32 unk0;
    s32 id;
    u16 flags;
    u8 unkA;
    u8 motionSlot;
    f32 *mtx;
    FVECTOR pos;
    IVECTOR rot;
    FVECTOR scale;
    GphGaObject *gaObjs;
    GphGaObject *gaObjsCopy;
    u16 child;
    u16 next;
    u16 groupPartCount;
    u8 pad4E[2];
    u8 drawFlags;
    u8 drawn;
    u16 unk52;
    u16 attr;
    u16 gsFlags;
    u8 alphaFix;
    u8 unk59;
    u8 unk5A;
    u8 prio;
    u8 effect;
    u8 pad5D;
    u16 gaObjCount;
    s16 uvScroll[4];
    s32 gsPkt;
    void *skinBuf;
    FVECTOR color;
    FVECTOR ambient;
    FVECTOR cullSphere;
} GphPart;
typedef struct GphModel {
    s32 unk0;
    s32 objId;
    u16 flags;
    s8 cull;
    u8 unkB;
    f32 *mtx;
    FVECTOR pos;
    IVECTOR rot;
    FVECTOR scale;
    u16 partCount;
    u8 pad42[2];
    GphPart *parts;
    f32 *restMtx;
    FMATRIX *viewMtx;
    f32 cullScale;
    u32 pktSize;
    GphGaObject *gaObjs;
    u16 gaObjCount;
    u8 pad5E[2];
    FVECTOR cullSphere;
    s32 motionMode;
    f32 blend;
    u8 pad78[8];
    GphMotSlot motion[2];
} GphModel;

void OccShakeForward(OccEntry *o) {
    OccShake *s = (OccShake *) (((u8 *) o) + 0x20);
    GphModel *e;
    GphPart *n;
    s32 i;
    s32 t;
    s32 d;
    s32 r;
    e = func_0020DD80(((OccShake *) (((u8 *) o) + 0x20))->id, d);
    if (s->part != 0) {
        n = func_00216C98(e, s->part);
    } else {
        n = (void *) 0;
    }
    for (i = 0; i < 3; i++) {
        if (s->wait[i] != 0) {
            s->wait[i]--;
            continue;
        }
        if (s->dir[i] == 0) {
            continue;
        }
        t = s->speed[i] + s->rot[i];
        do {
            s->rot[i] = t;
        }
        while (0);
        if (n != ((void *) 0)) {
            n->rot[i] = t;
        } else {
            e->rot[i] = t;
        }
        if (s->dir[i] > 0) {
            t = s->speed[i];
            r = t - s->accel;
            if ((r <= 0) && (t > 0)) {
                s->speed[i] = -t;
            } else {
                s->speed[i] = r;
            }
            if (s->base[i] < s->rot[i]) {
                continue;
            }
            d = s->swing[i] - s->decay;
            s->swing[i] = d;
            if (s->decay < d) {
                s->speed[i] = -d;
                s->dir[i] = -1;
            } else {
                s->dir[i] = 0;
            }
        } else
            if (s->dir[i] < 0) {
            t = s->speed[i];
            r = t + s->accel;
            if ((r >= 0) && (t < 0)) {
                s->speed[i] = -t;
            } else {
                s->speed[i] = r;
            }
            if (s->rot[i] < s->base[i]) {
                continue;
            }
            d = s->swing[i] - s->decay;
            s->swing[i] = d;
            if (s->decay < d) {
                s->speed[i] = d;
                s->dir[i] = 1;
            } else {
                s->dir[i] = 0;
            }
        }
    }
    if (((s->dir[0] == 0) && (s->dir[1] == 0)) && (s->dir[2] == 0)) {
        o->timer = 0;
    } else {
        o->timer = 1;
    }
}
