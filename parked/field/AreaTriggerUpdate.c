/* Score 2530: 5 instructions longer than the disc. */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[0x1E];
    u16 bits;
    u8 pad34[4];
    s16 anim;
    u8 pad3A[6];
    f32 time;
    u8 pad44[4];
    f32 moveX;
    u8 pad4C[4];
    f32 moveZ;
} Model1D1020;

typedef struct {
    u8 pad0[6];
    u16 lock;
    u16 flags;
    u8 padA[0xA];
    f32 vel[3];
    s32 heading;
    Model1D1020 *model;
} Obj1D1020;

typedef struct {
    u8 pad0[5];
    s8 kind;
    u8 pad6[6];
    Model1D1020 *model;
} Thing1D1020;

typedef struct {
    u8 pad0[0x10];
    u32 pressed;
} Pad1D1020;

extern s32 gBoxPushState;
extern Pad1D1020 *gFieldPad;
extern s32 gBoxPushFrame;
extern Model1D1020 *gBoxPushModel;
extern f32 gBoxPushMoved;
extern s32 gBoxPushHeading;
extern f32 gAreaBoxSideNormalX[];
extern f32 gAreaBoxSideNormalY[];
extern f32 gAreaBoxSideNormalZ;
extern f32 gAreaBoxSideExtent;
extern Thing1D1020 *gAreaTriggerArea;
extern Thing1D1020 *EvtAreaGet(s32 index);
extern f32 AreaTriggerBoxDistance(f32 *at, Thing1D1020 *box, f32 reach);
extern s32 AreaTriggerBoxFacing(f32 *at, Thing1D1020 *box, f32 reach);
extern s32 AreaBoxCornersHit(f32 *at, Thing1D1020 *box);
extern s32 AreaTriggerBoxInsideAreas(f32 *at, Thing1D1020 *box);
extern s32 AreaTriggerBoxTestSphere(f32 *at, Thing1D1020 *box);
extern s32 FldDirXZToAngle(f32 x, f32 z);
extern s32 FldObjMoveVelocity(Obj1D1020 *o, f32 *v, s32 arg2, f32 arg3);
extern s32 ChrMotIsEnd(Model1D1020 *model);
extern s32 SndAlloc(s32 id);
extern s32 SndPlayAt(s32 voice, s32 id, f32 *pos);

void AreaTriggerUpdate(Obj1D1020 *o) {
    f32 v[4];
    f32 p[4];
    f32 best;
    f32 d;
    f32 step;
    f32 len;
    Thing1D1020 *t;
    Thing1D1020 *found;
    Model1D1020 *m;
    Model1D1020 *m_2;
    u32 i;
    switch (gBoxPushState) {
        case 0:
            best = 50.0f;
            if (!(gFieldPad->pressed & 4)) {
            break;
        }
            found = 0;
            for (i = 0; (t = EvtAreaGet(i)) != 0; i++) {
            if ((t->kind == 2) && (t->model != 0)) {
                gBoxPushModel = t->model;
                if (t->model->bits & 0x20) {
                    f32 r;
                    p[0] = o->model->pos[0];
                    p[1] = o->model->pos[1] + 90.0f;
                    p[2] = o->model->pos[2];
                    r = AreaTriggerBoxDistance(p, t, 50.0f);
                    if ((r != 0.0f) && (r < best)) {
                        best = r;
                        found = t;
                    }
                }
            }
        }
            gBoxPushMoved = 0.0f;
            gBoxPushModel = 0;
            if (found != 0) {
            gBoxPushModel = found->model;
        }
            if (gBoxPushModel == 0) {
            break;
        }
            p[0] = o->model->pos[0];
            p[1] = o->model->pos[1] + 90.0f;
            p[2] = o->model->pos[2];
            if (AreaTriggerBoxFacing(p, found, 50.0f) == 0) {
            break;
        }
            gBoxPushHeading = FldDirXZToAngle(gAreaBoxSideNormalX[0], gAreaBoxSideNormalZ);
            o->heading = gBoxPushHeading;
            p[2] = gAreaBoxSideNormalZ * 10.0f;
            gAreaTriggerArea = found;
            p[0] = gAreaBoxSideNormalX[0] * 10.0f;
            p[1] = 0.0f;
            if (AreaBoxCornersHit(p, found) != 0) {
            break;
        }
            o->lock = 5;
            gBoxPushState++;
            gBoxPushFrame = 0;
        case 1:
            if (gBoxPushFrame == 0) {
            m = o->model;
            m->bits |= 0x1000;
            m->bits &= 0xF7FF;
            *((s32 *) (&m->time)) = 0;
            o->flags |= 0x40;
            o->flags &= 0xFF7F;
            v[0] = (-gAreaBoxSideNormalX[0]) + (-gAreaBoxSideNormalX[0]);
            v[1] = gAreaBoxSideNormalY[0] + gAreaBoxSideNormalY[0];
            v[2] = (-gAreaBoxSideNormalZ) + (-gAreaBoxSideNormalZ);
            m->anim = 0xB;
            FldObjMoveVelocity(o, v, 0, 10.0f);
            o->heading = gBoxPushHeading;
            o->vel[0] = 0.0f;
            o->vel[1] = 0.0f;
            o->vel[2] = 0.0f;
        }
            o->heading = gBoxPushHeading;
            if (ChrMotIsEnd(o->model) != 0) {
            gBoxPushFrame = 0;
            gBoxPushState++;
            break;
        }
            gBoxPushFrame++;
            break;
        case 2:
            m = o->model;
            o->heading = gBoxPushHeading;
            m->anim = 0xC;
            m->bits |= 0x800;
            if (m->time == 46.0f) {
            i = SndAlloc(0xD0D);
            if (i >= 0) {
                SndPlayAt(i, 0xD0D, o->model->pos);
            }
            m = o->model;
        }
            if ((46.0f < m->time) && (m->time < 90.0f)) {
            step = gAreaBoxSideExtent - gBoxPushMoved;
            d = 3.0f;
            if (step < d) {
                d = step;
            }
            p[0] = gAreaBoxSideNormalX[0] * d;
            p[1] = 0.0f;
            p[2] = gAreaBoxSideNormalZ * d;
            if (AreaTriggerBoxInsideAreas(p, gAreaTriggerArea) != 0) {
                AreaTriggerBoxTestSphere(p, gAreaTriggerArea);
                if (0.001f < (__builtin_fabsf(p[0]) + __builtin_fabsf(p[2]))) {
                    len = sqrtf((p[0] * p[0]) + (p[2] * p[2]));
                    o->vel[0] = gAreaBoxSideNormalX[0] * len;
                    o->vel[2] = gAreaBoxSideNormalZ * len;
                    m = gBoxPushModel;
                    m->moveZ = o->vel[2];
                    m->pos[0] += o->vel[0];
                    m->pos[2] += o->vel[2];
                    m->moveX = o->vel[0];
                    gBoxPushMoved += d;
                    if (gAreaBoxSideExtent > gBoxPushMoved) {
                        break;
                    }
                }
            }
            do {
                gBoxPushState = 3;
            }
            while (0);
            gBoxPushFrame = 0;
        } else {
            o->vel[2] = 0.0f;
            o->vel[0] = 0.0f;
            do {
                o->vel[1] = 0.0f;
            }
            while (0);
        }
            break;
        case 3:
            if (gBoxPushFrame == 0) {
            m_2 = o->model;
            m_2->anim = 0xD;
            m_2->bits &= 0xF7FF;
            *((s32 *) (&m_2->time)) = 0;
        }
            o->heading = gBoxPushHeading;
            o->vel[0] = 0.0f;
            o->vel[1] = 0.0f;
            o->vel[2] = 0.0f;
            if (ChrMotIsEnd(o->model) != 0) {
            o->flags |= 0x80;
            gBoxPushState = 0;
            gBoxPushFrame = 0;
            o->model->bits |= 0x800;
            o->lock = 0;
            o->flags &= 0xFFBF;
        }
            gBoxPushFrame++;
            break;
    }
}
