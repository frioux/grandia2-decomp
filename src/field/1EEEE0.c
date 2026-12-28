#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccChrMove {
    s16 target;
    s16 id;
    f32 pos[3];
    f32 speed;
    s16 yaw;
    s16 mode;
    s16 time;
    s16 area;
    f32 vel[3];
} OccChrMove;

typedef struct OccModel {
    u8 pad0[8];
    f32 pos[3];
} OccModel;

typedef struct OccChr {
    u8 pad0[0xC];
    OccModel *model;
    u8 pad10[0x14];
    s32 angle;
} OccChr;

typedef struct OccFoe {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 angle;
    OccModel *model;
    void *area;
} OccFoe;

OccChr *func_001D51C8(s32);
OccFoe *func_0020D248(s32);
OccFoe *func_001CEE38(s32);
void *func_001E1B18(s32);
s32 func_001F32C8(s32, s32);
s32 func_001F33D8(s16, s16, s32);
void func_001E7800(void *, s32, s32);
void func_001E7620(void *, s32);
void FldObjMoveTo(void *, f32 *, s32, f32);
void FldObjMoveToDirect(void *, f32 *, s32, f32);

void func_001EEEE0(OccEntry *o) {
    OccChrMove *a = (OccChrMove *)((u8 *)(o) + 0x20);
    s32 fl;
    s32 i;
    f32 f;
    s32 unused[4]; /* the original frame has room for it */

    fl = 0;
    if (o->flags & 0x100) {
        fl = 1;
    }
    if (o->flags & 0x200) {
        fl |= 2;
    }
    if (a->speed > 0.0f) {
        o->timer = 1;
    } else {
        o->timer = 0;
    }
    switch (a->target) {
    case 0: {
        OccChr *c = func_001D51C8(a->id);
        OccModel *m;
        if (c == 0 || (m = c->model) == 0) {
            break;
        }
        if (a->mode == 1) {
            o->timer = a->time;
            if (a->time == 0) {
                a->speed = 0.0f;
            } else {
                a->speed = 1.0f;
                f = 1.0f / a->time;
                a->vel[0] = (a->pos[0] - m->pos[0]) * f;
                a->vel[1] = (a->pos[1] - m->pos[1]) * f;
                a->vel[2] = (a->pos[2] - m->pos[2]) * f;
            }
        }
        if (a->speed > 0.0f) {
            if (a->mode != 0) {
                return;
            }
            FldObjMoveTo(c, a->pos, fl, a->speed);
            NO_TAIL_CALL();
            return;
        }
        m->pos[0] = a->pos[0];
        m->pos[1] = a->pos[1];
        m->pos[2] = a->pos[2];
        if (o->flags & 0x400) {
            c->angle = (s32)((double)a->yaw * 65536.0 / 360.0);
        }
        return;
    }
    case 1:
    case 5: {
        OccFoe *c;
        OccModel *m;
        if (a->target == 1) {
            c = func_0020D248(a->id);
        } else {
            c = func_001CEE38(a->id);
        }
        if (c == 0 || (m = c->model) == 0) {
            break;
        }
        if (a->mode == 1) {
            o->timer = a->time;
            if (a->time == 0) {
                a->speed = 0.0f;
            } else {
                a->speed = 1.0f;
                f = 1.0f / a->time;
                a->vel[0] = (a->pos[0] - m->pos[0]) * f;
                a->vel[1] = (a->pos[1] - m->pos[1]) * f;
                a->vel[2] = (a->pos[2] - m->pos[2]) * f;
            }
        }
        if (a->speed > 0.0f) {
            if (a->mode != 0) {
                return;
            }
            FldObjMoveToDirect(c, a->pos, fl, a->speed);
            NO_TAIL_CALL();
            return;
        }
        m->pos[0] = a->pos[0];
        m->pos[1] = a->pos[1];
        m->pos[2] = a->pos[2];
        if (o->flags & 0x400) {
            c->angle = (s32)((double)a->yaw * 65536.0 / 360.0);
        }
        if (o->flags & 0x800) {
            c->area = func_001E1B18(a->area);
        }
        return;
    }
    case 2: {
        OccFoe *lead = func_001CEE38(0);
        for (i = 1; i < 4; i++) {
            OccFoe *q = func_001CEE38(i);
            if (q != 0) {
                if (a->speed > 0.0f) {
                    FldObjMoveToDirect(q, lead->model->pos, fl, a->speed);
                } else {
                    OccModel *from = lead->model;
                    OccModel *to = q->model;
                    to->pos[0] = from->pos[0];
                    to->pos[1] = from->pos[1];
                    to->pos[2] = from->pos[2];
                    if (o->flags & 0x400) {
                        q->angle = lead->angle;
                    }
                }
            }
        }
        return;
    }
    case 3: {
        OccFoe *c = func_0020D248(9);
        if (func_001F32C8(1, 0xCE) == 0) {
            if (a->speed > 0.0f) {
                c->flags |= 0x40;
                func_001E7800(c->model, 0x1C00, 1);
                func_001E7800(c->model, 0x300, 0);
                if (o->flags & 0x100) {
                    func_001E7620(c->model, 4);
                    NO_TAIL_CALL();
                } else {
                    func_001E7620(c->model, 2);
                    NO_TAIL_CALL();
                }
            } else {
                c->flags &= ~0x40;
                func_001F33D8(1, 0xCE, 1);
                NO_TAIL_CALL();
            }
            return;
        }
        break;
    }
    case 4:
        if (func_001F32C8(1, 0xCE) != 0) {
            func_001F33D8(1, 0xCE, 0);
            o->timer = 0x5A;
            return;
        }
        break;
    case 6: {
        OccFoe *lead = func_001CEE38(0);
        OccChr *c = func_001D51C8(a->id);
        if (c != 0) {
            if (lead != 0) {
                c->model->pos[0] = lead->model->pos[0];
                c->angle = lead->angle;
                c->model->pos[1] = lead->model->pos[1];
                o->timer = 0;
                c->model->pos[2] = lead->model->pos[2];
            }
        }
        return;
    }
    }
    o->timer = 0;
}
