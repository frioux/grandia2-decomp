#include "common.h"
#include "slots.h"
#include "field_pad.h"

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

extern s32 gBoxPushState;
extern s32 gBoxPushFrame;
extern Model1D1020 *gBoxPushModel;
extern f32 gBoxPushMoved;
extern s32 gBoxPushHeading;
extern f32 gAreaBoxSideNormalX;
extern f32 gAreaBoxSideNormalY;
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

/* pushing and pulling a box - asked for, taking hold, moving it, letting go */
void AreaTriggerUpdate(Obj1D1020 *o) {
    f32 v[4];
    f32 p[4];
    f32 unused[4];
    f32 best;
    f32 d;
    f32 len; /* to the box, then of the step */
    Thing1D1020 *t;
    Thing1D1020 *found;
    Model1D1020 *m;
    s32 i;
    s32 n; /* the buttons pressed, then the n */

    switch (gBoxPushState) {
    case 0:
        best = 50.0f;
        n = gFieldPad->pressed;
        if (!(n & PAD_A)) {
            break;
        }
        found = 0;
        for (i = 0; (t = EvtAreaGet(i)) != 0; i++) {
            if (t->kind == 2 && t->model != 0) {
                gBoxPushModel = t->model;
                if (t->model->bits & 0x20) {
                    p[0] = o->model->pos[0];
                    p[1] = o->model->pos[1] + 90.0f;
                    p[2] = o->model->pos[2];
                    len = AreaTriggerBoxDistance(p, t, 50.0f);
                    if (len != 0.0f && len < best) {
                        best = len;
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
        o->heading = gBoxPushHeading = FldDirXZToAngle(gAreaBoxSideNormalX, gAreaBoxSideNormalZ);
        gAreaTriggerArea = found;
        p[0] = gAreaBoxSideNormalX * 10.0f;
        p[1] = 0.0f;
        p[2] = gAreaBoxSideNormalZ * 10.0f;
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
            m->bits &= ~0x800;
            m->time = 0.0f;
            o->flags |= 0x40;
            o->flags &= ~0x80;
            v[0] = -gAreaBoxSideNormalX * 2.0f;
            v[1] = gAreaBoxSideNormalY * 2.0f;
            v[2] = -gAreaBoxSideNormalZ * 2.0f;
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
        o->heading = gBoxPushHeading;
        o->model->anim = 0xC;
        o->model->bits |= 0x800;
        if (o->model->time == 46.0f) {
            n = SndAlloc(0xD0D);
            if (n >= 0) {
                SndPlayAt(n, 0xD0D, o->model->pos);
            }
        }
        if (o->model->time > 46.0f && o->model->time < 90.0f) {
            d = 3.0f;
            if (gAreaBoxSideExtent - gBoxPushMoved < d) {
                d = gAreaBoxSideExtent - gBoxPushMoved;
            }
            p[0] = gAreaBoxSideNormalX * d;
            p[1] = 0.0f;
            p[2] = gAreaBoxSideNormalZ * d;
            if (AreaTriggerBoxInsideAreas(p, gAreaTriggerArea) != 0) {
                AreaTriggerBoxTestSphere(p, gAreaTriggerArea);
                if (__builtin_fabsf(p[0]) + __builtin_fabsf(p[2]) > 0.001f) {
                    f32 x;
                    f32 z;

                    len = sqrtf(p[0] * p[0] + p[2] * p[2]);
                    x = gAreaBoxSideNormalX * len;
                    z = gAreaBoxSideNormalZ * len;
                    o->vel[0] = x;
                    o->vel[2] = z;
                    gBoxPushModel->pos[0] += x;
                    gBoxPushModel->pos[2] += z;
                    gBoxPushModel->moveX = x;
                    gBoxPushModel->moveZ = z;
                    gBoxPushMoved += d;
                    if (gBoxPushMoved >= gAreaBoxSideExtent) {
                        gBoxPushState = 3;
                        gBoxPushFrame = 0;
                    }
                } else {
                    gBoxPushState = 3;
                    gBoxPushFrame = 0;
                }
            } else {
                gBoxPushState = 3;
                gBoxPushFrame = 0;
            }
        } else {
            o->vel[0] = 0.0f;
            o->vel[1] = 0.0f;
            o->vel[2] = 0.0f;
        }
        break;
    case 3:
        if (gBoxPushFrame == 0) {
            o->model->anim = 0xD;
            o->model->bits &= ~0x800;
            o->model->time = 0.0f;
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
            o->flags &= ~0x40;
        }
        gBoxPushFrame++;
        break;
    }
}
