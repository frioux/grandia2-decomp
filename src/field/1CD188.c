#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[8];
    f32 pos[3];
} Model1CD188;
typedef struct  {
    s16 type;
    u8 pad2[5];
    u8 flags;
    u8 pad8[0x18];
    f32 move[3];
} Floor1CD188;
typedef struct  {
    u8 pad0[5];
    u8 unk5;
    s16 mode;
    u16 flags;
    u8 padA[6];
    f32 speed;
    f32 velX;
    f32 velY;
    f32 velZ;
    s32 heading;
    Model1CD188 *model;
    Floor1CD188 *floor;
    s32 extra;
} Obj1CD188;
extern s32 gMapSphereHitMask;
extern u8 mapPolyHitFlags;
extern void FldObjMoveCmdUpdate(Obj1CD188 *o, s32 extra);
extern Floor1CD188 *MapSphereMove(f32 *pos, f32 *vel, f32 radius);
extern void PartyMemberSelectMotion(Obj1CD188 *o, f32 speed);
extern void PartyMemberFaceVelocity(Obj1CD188 *o);
extern void PartyMemberStepSound(Obj1CD188 *o);
extern void ObjMotionHoldEndPartyModel(Model1CD188 *model);

void PartyMemberPhysics(Obj1CD188 *o) {
    f32 x;
    f32 y;
    f32 z;
    f32 len;
    u32 touch;
    Model1CD188 *m;
    if (o->extra != 0) {
        FldObjMoveCmdUpdate(o, o->extra);
    }
    if (o->mode == 1) {
        Floor1CD188 *floor = o->floor;
        do {
            if ((floor != 0) && (floor->type == 0x10)) {
                m = o->model;
                m->pos[0] += floor->move[0];
                m->pos[1] += floor->move[1];
                m->pos[2] += floor->move[2];
            }
        }
        while (0);
    }
    x = o->velX;
    y = o->velY;
    z = o->velZ;
    len = sqrtf(((x * x) + (y * y)) + (z * z));
    o->unk5 = 0;
    if (o->mode == 1) {
        if (o->flags & 4) {
            if ((o->floor != 0) && (len < 0.01f)) {
                o->velY = 0;
            } else {
                if (o->velY == 0.0f) {
                    *(volatile f32 *)&o->velY = o->velY - 8.166667f;
                } else {
                    *(volatile f32 *)&o->velY = o->velY - 16.333334f;
                }
                if (o->velY < (-200.0f)) {
                    o->velY = -200.0f;
                }
            }
        }
        x = o->velX;
        y = o->velY;
        z = o->velZ;
        len = sqrtf(((x * x) + (y * y)) + (z * z));
        if (!(len < 0.01f)) {
            touch = (o->flags >> 10) & 3;
            if (touch & 2) {
                touch |= 4;
            }
            if (touch != 0) {
                gMapSphereHitMask = touch;
                o->floor = MapSphereMove(o->model->pos, &o->velX, 40.0f);
                o->unk5 = mapPolyHitFlags;
            }
        }
    }
    x = o->velX;
    y = o->velY;
    z = o->velZ;
    o->model->pos[0] += o->velX;
    o->model->pos[1] += o->velY;
    o->model->pos[2] += o->velZ;
    o->speed = sqrtf(((x * x) + (y * y)) + (z * z));
    len = sqrtf((x * x) + (z * z));
    PartyMemberSelectMotion(o, len);
    PartyMemberFaceVelocity(o);
    ObjMotionHoldEndPartyModel(o->model);
    if (o->mode == 1) {
        PartyMemberStepSound(o);
    }
    if ((o->floor != 0) && (o->extra == 0)) {
        if (len > 0.5f) {
            o->velX *= 0.5f;
            o->velZ *= 0.5f;
        } else {
            o->velX = 0;
            o->velZ = 0;
        }
    }
}
