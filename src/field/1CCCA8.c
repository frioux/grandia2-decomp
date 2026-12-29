#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} Model1CCCA8;

typedef struct {
    u8 pad0[6];
    s16 unk6;
    u16 flags;
    u8 padA[4];
    s16 step;
    f32 speed;
    u8 pad14[0x10];
    Model1CCCA8 *model;
    s32 unk28;
} Obj1CCCA8;

extern s32 gEvtAreaStepSoundPriority;
extern s32 gEvtAreaStepSound;
extern s32 gPartyFootstepSound;
extern s32 SndAlloc(s32 sound);
extern void SndPlayAt(s32 handle, s32 sound, f32 *pos);

/* the sound of a footstep */
void PartyMemberStepSound(Obj1CCCA8 *o) {
    s32 limit;
    s8 step;
    f32 speed;
    if (!(o->flags & 1)) {
        return;
    }
    speed = o->speed;
    step = o->step;
    if (!(speed < 0.1f)) {
        limit = 0xC;
        if (speed < 11.99f) {
            limit = 0x10;
        }
        if (o->unk6 == 2) {
            limit = 0xC;
        }
        if (limit < step) {
            s32 sound;
            s32 handle;
            if (o->unk28 == 0) {
                return;
            }
            if (gEvtAreaStepSoundPriority == 0) {
                sound = gPartyFootstepSound;
            } else {
                sound = gEvtAreaStepSound + 0x3E8;
            }
            handle = SndAlloc(sound);
            if (handle >= 0) {
                SndPlayAt(handle, sound, o->model->pos);
            }
            step = 0;
        }
        step++;
        o->step = step;
    }
}

typedef struct {
    u8 pad0[0x18];
    s32 ang;
} Model1CCDA0;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0xA];
    f32 unk14;
    u8 pad18[4];
    f32 unk1C;
    s32 heading;
    Model1CCDA0 *model;
} Obj1CCDA0;

extern s32 FldDirXZToAngle(f32 x, f32 z);

void PartyMemberFaceVelocity(Obj1CCDA0 *o) {
    if (o->flags & 0x80) {
        f32 x = o->unk14;
        f32 z = o->unk1C;

        if (sqrtf(x * x + z * z) > 0.5f) {
            s32 a = FldDirXZToAngle(x, z);
            Model1CCDA0 *m;
            s32 v;
            s32 turned;

            m = o->model;
            do {
                turned = a - 0x8000;
            } while (0);
            o->heading = a;
            v = turned & 0xFFFF;
            m->ang = v;
            return;
        }
    }
    o->model->ang = (o->heading - 0x8000) & 0xFFFF;
}

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} Model1CCE50;
typedef struct {
    s16 type;
    u8 pad2[5];
    u8 flags;
    u8 pad8[0x18];
    f32 move[3];
} Floor1CCE50;
typedef struct {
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
    Model1CCE50 *model;
    Floor1CCE50 *floor;
    s32 extra;
} Obj1CCE50;
extern s32 gMapSphereHitMask;
extern u8 mapPolyHitFlags;
extern void CamTiltModeSet(void);
extern void FldObjMoveCmdUpdate(Obj1CCE50 *o, s32 extra);
extern Floor1CCE50 *MapSphereMove(f32 *pos, f32 *vel, f32 radius);
extern void AreaTriggerUpdate(Obj1CCE50 *o);
extern void PartyMemberSelectMotion(Obj1CCE50 *o, f32 speed);
extern void ObjMotionHoldEndPartyModel(Model1CCE50 *model);

/* one frame of a figure the player walks: the floor's push, gravity, collision and the move.
   The empty loops stand for checks compiled out of the game; the code differs without them. */
void PartyLeaderPhysics(Obj1CCE50 *o) {
    f32 len;
    f32 x;
    f32 y;
    f32 z;
    f32 speed;
    u32 touch;
    Model1CCE50 *model;
    Floor1CCE50 *floor;
    model = o->model;
    speed = o->speed;
    if (speed > 11.99f) {
        CamTiltModeSet();
    }
    if (o->extra != 0) {
        FldObjMoveCmdUpdate(o, o->extra);
    }
    floor = o->floor;
    do {
        if (((floor != 0) && (floor->type == 0x10)) && (floor->flags & 1)) {
            do {
            } while (0);
            model->pos[0] += floor->move[0];
            model->pos[1] += floor->move[1];
            model->pos[2] += floor->move[2];
        }
    } while (0);
    do {
    } while (0);
    if (o->flags & 4) {
        if ((floor == 0) || (!(speed < 0.01f))) {
            if (floor != 0) {
                o->velY -= 8.166667f;
            } else {
                o->velY -= 16.333334f;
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
    do {
    } while (0);
    o->unk5 = 0;
    if (!(len < 0.01f)) {
        f32 *pos = o->model->pos;
        touch = (o->flags >> 10) & 3;
        if (touch & 2) {
            touch |= 4;
        }
        if (touch != 0) {
            gMapSphereHitMask = touch;
            o->floor = MapSphereMove(pos, &o->velX, 40.0f);
            o->unk5 = mapPolyHitFlags;
        }
    }
    AreaTriggerUpdate(o);
    x = o->velX;
    y = o->velY;
    z = o->velZ;
    len = sqrtf(((x * x) + (y * y)) + (z * z));
    if (0.1f <= len) {
        o->speed = len;
        o->model->pos[0] += o->velX;
        o->model->pos[1] += o->velY;
        o->model->pos[2] += o->velZ;
    } else {
        o->speed = 0;
        o->velX = 0;
        o->velY = 0;
        o->velZ = 0;
    }
    o->heading = o->heading & 0xFFFF;
    if (o->heading & 0x8000) {
        o->heading -= 0x10000;
    }
    len = sqrtf((x * x) + (z * z));
    PartyMemberSelectMotion(o, len);
    PartyMemberStepSound((Obj1CCCA8 *)o);
    PartyMemberFaceVelocity((Obj1CCDA0 *)o);
    ObjMotionHoldEndPartyModel(o->model);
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
