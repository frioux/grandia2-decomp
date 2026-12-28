#include "common.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[4];
    s32 heading;
} Model;

typedef struct Sense {
    u8 pad0[2];
    s16 range;
    s16 fov;
    u8 pad6;
    u8 flags;
} Sense;

typedef struct Obj {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    Model *model;
    u8 pad10[0x3C];
    Sense *sense;
    u8 pad50[0x60];
    f32 radius;
} Obj;

typedef struct Chr {
    u8 pad0[0x24];
    Model *model;
} Chr;

Chr *func_001CEE38(s32);

/* Says whether an enemy can see the leader: in range and inside its field of
 * view. */
s32 ChrTenantCanSeeLeader(Obj *o) {
    Vec4 d;
    Model *p;
    f32 ax, az, dist, facing, len, angle, diff;

    if (!(o->sense->flags & 4) || o->sense->range == 0 || o->sense->fov == 0) {
        return 0;
    }
    if (!(o->flags & 1)) {
        return 0;
    }
    if (o->flags & 0x40) {
        return 0;
    }
    if (o->flags & 0x8000) {
        return 0;
    }
    p = func_001CEE38(0)->model;
    d.x = p->pos[0] - o->model->pos[0];
    ax = __builtin_fabsf(d.x);
    d.y = p->pos[1] - o->model->pos[1];
    d.z = p->pos[2] - o->model->pos[2];
    az = __builtin_fabsf(d.z);
    dist = (*(f32 (**)(f32))0x100A4C)(ax * ax + az * az);
    if (o->sense->range + o->radius < dist) {
        return 0;
    }
    facing = 180.0f - (f32)((double)o->model->heading * 360.0 * (1.0 / 65536.0));
    d.z = -d.z;
    len = (*(f32 (**)(Vec4 *, Vec4 *))0x100730)(&d, &d);
    len = (*(f32 (**)(f32))0x100A4C)(len);
    if (len > 0.0f) {
        angle = (s32)((double)(*(f32 (**)(f32))0x101908)(d.x / len) * 65536.0 / 6.283184);
        if (d.z < 0.0f) {
            angle = 32768.0f - angle;
        }
    }
    diff = (f32)((double)angle * 360.0 * (1.0 / 65536.0)) - facing;
    if (diff < -360.0f) {
        diff += 360.0f;
    }
    if (360.0f < diff) {
        diff -= 360.0f;
    }
    if (180.0f < diff) {
        diff = 360.0f - diff;
    }
    if (diff < -180.0f) {
        diff = -360.0f - diff;
    }
    if (o->sense->fov / 2 < __builtin_fabsf(diff)) {
        return 0;
    }
    if ((o->flags & 4) && 200.0f < d.y) {
        return 0;
    }
    return 1;
}
