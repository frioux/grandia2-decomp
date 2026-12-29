#include "common.h"
#include "slots.h"

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;

typedef struct Chr {
    u8 pad0[0x24];
    Model *model;
} Chr;

typedef struct Obj {
    u8 pad0[0xC];
    Model *model;
    u8 pad10[0x14];
    s32 heading;
} Obj;

typedef f32 Vec4[4] __attribute__((aligned(16)));

Chr *PartyMemberGet(s32);

/* Turns an object to face away from the leader. */
void ChrTurnToPlayer(Obj *o) {
    Vec4 d;
    Model *p = PartyMemberGet(0)->model;
    f32 len;
    s32 a;

    d[0] = p->pos[0] - o->model->pos[0];
    d[1] = p->pos[1] - o->model->pos[1];
    d[2] = p->pos[2] - o->model->pos[2];
    len = njInnerProduct(d, d);
    len = njSqrt(len);
    if (len > 0.0f) {
        a = (s32)((double)asinf(d[0] / len) * 65536.0 / 6.283184);
        if (d[2] < 0.0f) {
            a = 0x8000 - a;
        }
    }
    o->heading = (u16)(a - 0x8000);
}
