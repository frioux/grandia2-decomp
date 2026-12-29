#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[4];
    s32 angle;
} Model1CD498;
typedef struct  {
    u8 pad0[5];
    u8 unk5;
    s16 mode;
    u16 flags;
    u8 padA[0xA];
    f32 velX;
    f32 velY;
    f32 velZ;
    s32 heading;
    Model1CD498 *model;
    s32 floor;
    s32 extra;
} Obj1CD498;
extern s32 gMapSphereHitMask;
extern u8 mapPolyHitFlags;
extern void FldObjMoveCmdUpdate(Obj1CD498 *o, s32 extra);
extern s32 MapSphereMove(f32 *pos, f32 *vel, f32 radius);
extern void PartyMemberSelectMotion(Obj1CD498 *o, f32 speed);
extern void PartyMemberFaceVelocity(Obj1CD498 *o);
extern void ObjMotionHoldEndPartyModel(Model1CD498 *model);

void PartyGuestPhysics(Obj1CD498 *o) {
    f32 x;
    f32 y;
    f32 z;
    f32 len;
    u32 touch;
    Model1CD498 *m;
    if (o->extra != 0) {
        FldObjMoveCmdUpdate(o, o->extra);
    }
    x = o->velX;
    y = o->velY;
    z = o->velZ;
    len = sqrtf(((x * x) + (y * y)) + (z * z));
    do {
    }
    while (0);
    if (o->floor == 0) {
        if (o->flags & 4) {
            o->velY -= 16.333334f;
            if (o->velY < (-200.0f)) {
                o->velY = -200.0f;
            }
        }
    }
    o->unk5 = 0;
    if (o->flags & 2) {
        do {
        }
        while (0);
        if (!(len < 0.1f)) {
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
    m = o->model;
    m->pos[0] += o->velX;
    m->pos[1] += o->velY;
    m->pos[2] += o->velZ;
    if (o->mode != 2) {
        PartyMemberSelectMotion(o, len);
        sqrtf((x * x) + (z * z));
        PartyMemberFaceVelocity(o);
        ObjMotionHoldEndPartyModel(o->model);
    } else {
        m->angle = (o->heading - 0x8000) & 0xFFFF;
    }
}
