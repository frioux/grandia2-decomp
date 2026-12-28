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

extern s32 func_001CEC80(f32 x, f32 z);

void func_001CCDA0(Obj1CCDA0 *o) {
    if (o->flags & 0x80) {
        f32 x = o->unk14;
        f32 z = o->unk1C;

        if ((*(f32 (**)(f32))0x101994)(x * x + z * z) > 0.5f) {
            s32 a = func_001CEC80(x, z);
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
