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

extern s32 D_00238B08;
extern s32 D_00246D64;
extern Model1D1020 *D_00246D68;
extern f32 D_00246D6C;
extern s32 D_00246D70;
extern f32 D_00246D74;
extern f32 D_00246D78;
extern f32 D_00246D7C;
extern f32 D_00246D80;
extern Thing1D1020 *D_00246D84;
extern Thing1D1020 *EvtAreaGet(s32 index);
extern f32 AreaTriggerBoxDistance(f32 *at, Thing1D1020 *box, f32 reach);
extern s32 AreaTriggerBoxFacing(f32 *at, Thing1D1020 *box, f32 reach);
extern s32 func_001D1DF0(f32 *at, Thing1D1020 *box);
extern s32 func_001D2078(f32 *at, Thing1D1020 *box);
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

    switch (D_00238B08) {
    case 0:
        best = 50.0f;
        n = gFieldPad->pressed;
        if (!(n & PAD_A)) {
            break;
        }
        found = 0;
        for (i = 0; (t = EvtAreaGet(i)) != 0; i++) {
            if (t->kind == 2 && t->model != 0) {
                D_00246D68 = t->model;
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
        D_00246D6C = 0.0f;
        D_00246D68 = 0;
        if (found != 0) {
            D_00246D68 = found->model;
        }
        if (D_00246D68 == 0) {
            break;
        }
        p[0] = o->model->pos[0];
        p[1] = o->model->pos[1] + 90.0f;
        p[2] = o->model->pos[2];
        if (AreaTriggerBoxFacing(p, found, 50.0f) == 0) {
            break;
        }
        o->heading = D_00246D70 = FldDirXZToAngle(D_00246D74, D_00246D7C);
        D_00246D84 = found;
        p[0] = D_00246D74 * 10.0f;
        p[1] = 0.0f;
        p[2] = D_00246D7C * 10.0f;
        if (func_001D1DF0(p, found) != 0) {
            break;
        }
        o->lock = 5;
        D_00238B08++;
        D_00246D64 = 0;
    case 1:
        if (D_00246D64 == 0) {
            m = o->model;
            m->bits |= 0x1000;
            m->bits &= ~0x800;
            m->time = 0.0f;
            o->flags |= 0x40;
            o->flags &= ~0x80;
            v[0] = -D_00246D74 * 2.0f;
            v[1] = D_00246D78 * 2.0f;
            v[2] = -D_00246D7C * 2.0f;
            m->anim = 0xB;
            FldObjMoveVelocity(o, v, 0, 10.0f);
            o->heading = D_00246D70;
            o->vel[0] = 0.0f;
            o->vel[1] = 0.0f;
            o->vel[2] = 0.0f;
        }
        o->heading = D_00246D70;
        if (ChrMotIsEnd(o->model) != 0) {
            D_00246D64 = 0;
            D_00238B08++;
            break;
        }
        D_00246D64++;
        break;
    case 2:
        o->heading = D_00246D70;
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
            if (D_00246D80 - D_00246D6C < d) {
                d = D_00246D80 - D_00246D6C;
            }
            p[0] = D_00246D74 * d;
            p[1] = 0.0f;
            p[2] = D_00246D7C * d;
            if (func_001D2078(p, D_00246D84) != 0) {
                AreaTriggerBoxTestSphere(p, D_00246D84);
                if (__builtin_fabsf(p[0]) + __builtin_fabsf(p[2]) > 0.001f) {
                    f32 x;
                    f32 z;

                    len = sqrtf(p[0] * p[0] + p[2] * p[2]);
                    x = D_00246D74 * len;
                    z = D_00246D7C * len;
                    o->vel[0] = x;
                    o->vel[2] = z;
                    D_00246D68->pos[0] += x;
                    D_00246D68->pos[2] += z;
                    D_00246D68->moveX = x;
                    D_00246D68->moveZ = z;
                    D_00246D6C += d;
                    if (D_00246D6C >= D_00246D80) {
                        D_00238B08 = 3;
                        D_00246D64 = 0;
                    }
                } else {
                    D_00238B08 = 3;
                    D_00246D64 = 0;
                }
            } else {
                D_00238B08 = 3;
                D_00246D64 = 0;
            }
        } else {
            o->vel[0] = 0.0f;
            o->vel[1] = 0.0f;
            o->vel[2] = 0.0f;
        }
        break;
    case 3:
        if (D_00246D64 == 0) {
            o->model->anim = 0xD;
            o->model->bits &= ~0x800;
            o->model->time = 0.0f;
        }
        o->heading = D_00246D70;
        o->vel[0] = 0.0f;
        o->vel[1] = 0.0f;
        o->vel[2] = 0.0f;
        if (ChrMotIsEnd(o->model) != 0) {
            o->flags |= 0x80;
            D_00238B08 = 0;
            D_00246D64 = 0;
            o->model->bits |= 0x800;
            o->lock = 0;
            o->flags &= ~0x40;
        }
        D_00246D64++;
        break;
    }
}
