#include "common.h"
#include "slots.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;

typedef struct Chr {
    u8 pad0[5];
    u8 flags;
    u8 pad6[0x1A];
    s32 heading;
    Model *model;
} Chr;

extern u16 gMsgState;

Chr *PartyMemberGet(s32);
void ChrMoveTowardPos(Chr *, f32 *, s32, s32);

/* Turns the leader towards a place and walks there when it is far enough. */
s32 ChrTalkApproach(f32 *to) {
    Vec4 d;
    Chr *c = PartyMemberGet(0);
    f32 ax, az, dist, len;
    s32 angle;

    d.x = to[0] - c->model->pos[0];
    ax = d.x * d.x;
    d.y = to[1] - c->model->pos[1];
    d.z = to[2] - c->model->pos[2];
    az = d.z * d.z;
    dist = njSqrt(ax + az);
    len = (*(f32 (**)(Vec4 *, Vec4 *))njInnerProductSlot)(&d, &d);
    len = njSqrt(len);
    if (len > 0.0f) {
        angle = (double)asinf(d.x / len) * 65536.0 / 6.283184;
        if (d.z < 0.0f) {
            angle = 0x8000 - angle;
        }
    }
    c->heading = (angle - 0x8000) & 0xFFFF;
    if ((gMsgState & 0xF000) != 0x5000) {
        if (100.0f < dist && !(c->flags & 2)) {
            ChrMoveTowardPos(c, to, 10, 1);
            return 1;
        }
    }
    return 0;
}
