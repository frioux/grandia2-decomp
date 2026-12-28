#include "common.h"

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

extern s32 D_00239888;
extern s32 D_0023988C;
extern s32 D_00238A70;
extern s32 SndAlloc(s32 sound);
extern void SndPlayAt(s32 handle, s32 sound, f32 *pos);

/* the sound of a footstep */
void func_001CCCA8(Obj1CCCA8 *o) {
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
            if (D_00239888 == 0) {
                sound = D_00238A70;
            } else {
                sound = D_0023988C + 0x3E8;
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

void func_001CCDA0(Obj1CCDA0 *o) {
    if (o->flags & 0x80) {
        f32 x = o->unk14;
        f32 z = o->unk1C;

        if ((*(f32 (**)(f32))0x101994)(x * x + z * z) > 0.5f) {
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
extern s32 D_00239E84;
extern u8 mapPolyHitFlags;
extern void func_00213B48(void);
extern void FldObjMoveCmdUpdate(Obj1CCE50 *o, s32 extra);
extern Floor1CCE50 *func_001DE748(f32 *pos, f32 *vel, f32 radius);
extern void func_001D1020(Obj1CCE50 *o);
extern void func_001CCBE0(Obj1CCE50 *o, f32 speed);
extern void func_001CB900(Model1CCE50 *model);

/* one frame of a figure the player walks: the floor's push, gravity, collision and the move.
   The empty loops stand for checks compiled out of the game; the code differs without them. */
void func_001CCE50(Obj1CCE50 *o) {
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
        func_00213B48();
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
    len = (*((f32(**)(f32))0x101994))(((x * x) + (y * y)) + (z * z));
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
            D_00239E84 = touch;
            o->floor = func_001DE748(pos, &o->velX, 40.0f);
            o->unk5 = mapPolyHitFlags;
        }
    }
    func_001D1020(o);
    x = o->velX;
    y = o->velY;
    z = o->velZ;
    len = (*((f32(**)(f32))0x101994))(((x * x) + (y * y)) + (z * z));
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
    len = (*((f32(**)(f32))0x101994))((x * x) + (z * z));
    func_001CCBE0(o, len);
    func_001CCCA8((Obj1CCCA8 *)o);
    func_001CCDA0((Obj1CCDA0 *)o);
    func_001CB900(o->model);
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
