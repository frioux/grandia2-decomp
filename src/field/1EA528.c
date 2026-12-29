#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccScale {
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
} OccScale;

typedef union VecU {
    f32 f[3];
    s16 h[6];
} VecU;

typedef struct ScaleArea {
    u8 pad0[0x44];
    f32 scale[3];
} ScaleArea;

typedef struct ScaleFlare {
    u8 pad0[0xC];
    f32 scale;
} ScaleFlare;

void *FldObjGet(s32);
void *ChrModelFindPart(void *, s32);
void ChrObjGetScaleOccOp(void *, f32 *);
void ChrObjSetScaleOccOp(void *, f32 *);
void ObjGetScaleOccOp(void *, f32 *);
void ObjSetScaleOccOp(void *, f32 *);
ScaleArea *EvtAreaGet(s32);
ScaleFlare *FldBgFindById(s16);
void OccInterpVec(OccEntry *, f32 *);

typedef f32 Vec4[4] __attribute__((aligned(16)));

void OccScaleForward(OccEntry *o) {
    OccScale *s = (OccScale *)((u8 *)(o) + 0x20);
    Vec4 v;
    void *model;
    ScaleArea *a;
    ScaleFlare *f;
    s32 i;
    s32 k;

    switch (s->ease) {
    case 0:
        if (s->count > 0) {
            s->count--;
            o->timer++;
            break;
        }
        switch (((OccScale *)((u8 *)(o) + 0x20))->target) {
        case 0:
            if (o->flags & 0x100) {
                model = FldObjGet(s->id);
                if (model == 0) {
                    return;
                }
                for (i = s->part; i <= s->last; i++) {
                    void *p = ChrModelFindPart(model, i);
                    if (p != 0) {
                        ChrObjGetScaleOccOp(p, v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta[k] != 0.0f) {
                                v[k] += s->delta[k];
                            }
                        }
                        ChrObjSetScaleOccOp(p, v);
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                    void *n = FldObjGet(s->id + i);
                    if (n != 0) {
                        ObjGetScaleOccOp(n, v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta[k] != 0.0f) {
                                v[k] += s->delta[k];
                            }
                        }
                        ObjSetScaleOccOp(n, v);
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i < s->last + 1; i++) {
                a = EvtAreaGet(s->id + i);
                if (a != 0) {
                    a->scale[0] += s->delta[0];
                    a->scale[1] += s->delta[1];
                    a->scale[2] += s->delta[2];
                }
            }
            /* no break, as in the original */
        case 2:
            f = FldBgFindById(s->id);
            f->scale += s->delta[0];
            break;
        }
        for (k = 0; k < 3; k++) {
            VecU *d = (VecU *)s->delta;
            if (d->f[k] != 0.0f) {
                d->f[k] += s->accel;
            }
        }
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        OccInterpVec(o, v);
        switch (((OccScale *)((u8 *)(o) + 0x20))->target) {
        case 0: {
            void *h = FldObjGet(s->id);
            if (o->flags & 0x100) {
                ChrObjSetScaleOccOp(ChrModelFindPart(h, s->part), v);
            } else {
                ObjSetScaleOccOp(h, v);
            }
            break;
        }
        case 1:
            {
                f32 *d = EvtAreaGet(s->id)->scale;
                f32 *src = v;
                *d++ = *src++;
                *d++ = *src++;
                *d++ = *src++;
            }
            break;
        case 2:
            f = FldBgFindById(s->id);
            f->scale = v[0];
            break;
        }
        break;
    }
}
