#include "common.h"

typedef f32 Vec4[4] __attribute__((aligned(16)));

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccMove {
    s16 target;
    s16 ease;
    s16 id;
    s16 part;
    s16 last;
    s16 time;
    f32 to[3];
    s16 interval;
    u8 pad1A[2];
    f32 accel;
    s16 sound;
    u8 pad22[2];
    f32 from[3];
    f32 delta[3];
    s16 count;
} OccMove;

typedef struct MovePos {
    u8 pad0[8];
    f32 pos[3];
} MovePos;

typedef struct MoveArea {
    u8 pad0[0x10];
    MovePos *model;
} MoveArea;

typedef struct MoveFlare {
    u8 pad0[0x14];
    f32 pos[2];
} MoveFlare;

void *FldObjGet(s32);
void *ChrModelFindPart(void *, s32);
void ChrObjGetPositionOccOp(void *, f32 *);
void ChrObjSetPositionOccOp(void *, f32 *);
void ObjGetPositionOccOp(void *, f32 *);
void ObjMoveToOccOp(void *, f32 *);
void *EvtAreaGet(s32);
void EvtAreaGetPosOccOp(void *, f32 *);
void EvtAreaSetPosOccOp(void *, f32 *);
void *FldPointLightGet(s32);
void LightGetPositionOccOp(void *, f32 *);
void LightSetPositionOccOp(void *, f32 *);
MoveFlare *FldBgFindById(s16);
MoveArea *func_001F3BD0(s16);
void FldLensFlareSetOn(s32);
void FldLensFlareGet(s16 *, s16 *, f32 *, f32 *);
void FldLensFlareSet(f32 *);
void FldLensFlareSetOffset(f32 *);
void OccInterpVec(OccEntry *, f32 *);

/* The delta as the original code treats it: stores to it may change the
 * s16 fields too. */
typedef union VecU {
    f32 f[3];
    s16 h[6];
} VecU;

void OccMoveBackward(OccEntry *o) {
    OccMove *s = (OccMove *)((u8 *)(o) + 0x20);
    Vec4 v;
    Vec4 eye1;
    Vec4 at1;
    s16 cam1[2];
    Vec4 eye2;
    Vec4 at2;
    s16 cam2[4];
    Vec4 eye3;
    Vec4 at3;
    s16 cam4[2];
    void *model;
    MoveFlare *f;
    MovePos *a;
    s32 i;
    s32 k;

    switch (s->ease) {
    case 0:
        if (s->count > 0) {
            s->count--;
            o->timer++;
            break;
        }
        for (k = 0; k < 3; k++) {
            VecU *d = (VecU *)((u8 *)o + 0x50);
            if (d->f[k] != 0.0f) {
                d->f[k] -= s->accel;
            }
        }
        switch (s->target) {
        case 0:
            if (o->flags & 0x100) {
                model = FldObjGet(s->id);
                if (model == 0) {
                    return;
                }
                for (i = s->part; i <= s->last; i++) {
                    void *p = ChrModelFindPart(model, i);
                    if (p != 0) {
                        ChrObjGetPositionOccOp(p, v);
                        for (k = 0; k < 3; k++) {
                            if (((OccMove *)((u8 *)(o) + 0x20))->delta[k] != 0.0f) {
                                v[k] -= ((OccMove *)((u8 *)(o) + 0x20))->delta[k];
                            }
                        }
                        ChrObjSetPositionOccOp(p, v);
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                    void *m = FldObjGet(s->id + i);
                    if (m != 0) {
                        ObjGetPositionOccOp(m, v);
                        for (k = 0; k < 3; k++) {
                            if (((OccMove *)((u8 *)(o) + 0x20))->delta[k] != 0.0f) {
                                v[k] -= ((OccMove *)((u8 *)(o) + 0x20))->delta[k];
                            }
                        }
                        ObjMoveToOccOp(m, v);
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i <= s->last; i++) {
                void *m = EvtAreaGet(s->id + i);
                if (m != 0) {
                    EvtAreaGetPosOccOp(m, v);
                    for (k = 0; k < 3; k++) {
                        if (((OccMove *)((u8 *)(o) + 0x20))->delta[k] != 0.0f) {
                            v[k] -= ((OccMove *)((u8 *)(o) + 0x20))->delta[k];
                        }
                    }
                    EvtAreaSetPosOccOp(m, v);
                }
            }
            break;
        case 3:
            for (i = 0; i <= s->last; i++) {
                void *m = FldPointLightGet(s->id + i);
                if (m != 0) {
                    LightGetPositionOccOp(m, v);
                    for (k = 0; k < 3; k++) {
                        if (((OccMove *)((u8 *)(o) + 0x20))->delta[k] != 0.0f) {
                            v[k] -= ((OccMove *)((u8 *)(o) + 0x20))->delta[k];
                        }
                    }
                    LightSetPositionOccOp(m, v);
                }
            }
            break;
        case 4:
            f = FldBgFindById(s->id);
            for (k = 0; k < 2; k++) {
                f->pos[k] -= ((OccMove *)((u8 *)(o) + 0x20))->delta[k];
            }
            break;
        case 5:
            for (i = 0; i <= s->last; i++) {
                MoveArea *area = func_001F3BD0(s->id + i);
                if (area != 0) {
                    a = area->model;
                    a->pos[0] -= s->delta[0];
                    a->pos[1] -= s->delta[1];
                    a->pos[2] -= s->delta[2];
                }
            }
            break;
        case 6:
            FldLensFlareGet(&cam1[0], &cam1[1], eye1, at1);
            if (__builtin_fabsf(s->to[0]) >= 0.1) {
                eye1[0] -= s->delta[0];
            }
            if (__builtin_fabsf(s->to[1]) >= 0.1) {
                eye1[1] -= s->delta[1];
            }
            if (__builtin_fabsf(s->to[2]) >= 0.1) {
                eye1[2] -= s->delta[2];
            }
            FldLensFlareSet(eye1);
            break;
        case 7:
            FldLensFlareGet(&cam2[0], &cam2[1], eye2, at2);
            at2[0] -= s->delta[0];
            at2[1] -= s->delta[1];
            FldLensFlareSetOffset(at2);
            break;
        case 2:
            break;
        }
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        OccInterpVec(o, v);
        switch (((OccMove *)((u8 *)(o) + 0x20))->target) {
        case 0:
        {
            void *h = FldObjGet(s->id);
            if (o->flags & 0x100) {
                ChrObjSetPositionOccOp(ChrModelFindPart(h, s->part), v);
            } else {
                ObjMoveToOccOp(h, v);
            }
            break;
        }
        case 1:
            EvtAreaSetPosOccOp(EvtAreaGet(s->id), v);
            break;
        case 2:
            break;
        case 3:
            LightSetPositionOccOp(FldPointLightGet(s->id), v);
            break;
        case 4:
            f = FldBgFindById(s->id);
            f->pos[0] = v[0];
            f->pos[1] = v[1];
            break;
        case 5:
        {
            MoveArea *ar = func_001F3BD0(s->id);
            ar->model->pos[0] = v[0];
            ar->model->pos[1] = v[1];
            ar->model->pos[2] = v[2];
            break;
        }
        case 6:
            FldLensFlareGet(&cam2[2], &cam2[3], eye2, eye1);
            if (__builtin_fabsf(s->to[0]) >= 0.1) {
                eye2[0] = v[0];
            }
            if (__builtin_fabsf(s->to[1]) >= 0.1) {
                eye2[1] = v[1];
            }
            if (__builtin_fabsf(s->to[2]) >= 0.1) {
                eye2[2] = v[2];
            }
            FldLensFlareSet(eye2);
            break;
        case 7:
            FldLensFlareGet(&cam4[0], &cam4[1], eye3, at3);
            at3[0] = v[0];
            at3[1] = v[1];
            FldLensFlareSetOffset(at3);
            break;
        }
        break;
    }
}
