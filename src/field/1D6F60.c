#include "common.h"
#include "slots.h"

extern s32 SndAlloc(s16);
extern s32 SndPlayAt(s32, s16, s32);
extern void SndFree(s32);

s32 ChrTenantSoundPlayAt(s16 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = SndAlloc(arg0);
    if (SndPlayAt(temp_v0, arg0, arg1) == -8) {
        SndFree(temp_v0);
    }
    return temp_v0;
}

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
} Model1D6FD0;
typedef struct {
    u16 unk0;
    s16 count;
    f32 x0;
    f32 z0;
    f32 x1;
    f32 z1;
} Motion1D6FD0;
typedef struct {
    u8 pad0[0xA];
    s16 base;
    s16 range;
    u8 padE[4];
    s16 timer;
} Sub1D6FD0;
typedef struct {
    u8 pad0[4];
    u16 mode;
    u8 pad6[6];
    Model1D6FD0 *model;
    u8 pad10[8];
    f32 velX;
    f32 velY;
    f32 velZ;
    s32 heading;
    u8 pad28[0xC];
    s32 angle;
    u8 pad38[0xC];
    s8 area;
    s8 state;
    u8 pad46[6];
    Sub1D6FD0 *sub;
    u8 pad50[0x50];
    Motion1D6FD0 *motions[4];
} Act1D6FD0;
extern void ChrTenantAiSetMode(Act1D6FD0 *o, s32 state);

/* turns a figure back once its next step would leave the box of its motion */
s32 ChrTenantCheckLeaveArea(Act1D6FD0 *o) {
    f32 v[4];
    f32 x;
    f32 z;
    Model1D6FD0 *m;
    if (o->mode == 0) {
        return 0;
    }
    if (o->velX == 0.0f) {
        if (o->velZ == 0.0f) {
            return 0;
        }
    }
    if (o->motions[o->area]->x0 <= o->motions[o->area]->x1) {
        v[0] = o->motions[o->area]->x0;
        v[2] = o->motions[o->area]->x1;
    } else {
        v[0] = o->motions[o->area]->x1;
        v[2] = o->motions[o->area]->x0;
    }
    if (o->motions[o->area]->z0 <= o->motions[o->area]->z1) {
        v[1] = o->motions[o->area]->z0;
        v[3] = o->motions[o->area]->z1;
    } else {
        v[1] = o->motions[o->area]->z1;
        v[3] = o->motions[o->area]->z0;
    }
    m = o->model;
    x = m->x + o->velX;
    if ((v[0] <= x) && (x <= v[2])) {
        z = m->z + o->velZ;
        if ((v[1] <= z) && (z <= v[3])) {
            return 0;
        }
    }
    if (((o->state != 4) && (o->state != 8)) && (o->state != 10)) {
        ChrTenantAiSetMode(o, 3);
        {
            Sub1D6FD0 *p = o->sub;

            if (p != 0) {
                s32 base;
                s32 value;

                base = p->base;
                if (p->range == 0) {
                    value = base;
                } else {
                    value = base + syRand() % o->sub->range;
                }
                p->timer = value;
            }
        }
        o->velY = (o->velZ = 0.0f);
        o->velX = 0.0f;
        o->heading = (o->angle * 65536.0) / 360.0;
        return 1;
    }
    return 0;
}
