/* Score 1471: a member of the party hops between the two levels of a
 * ladder. Control flow and data are worked out; register allocation of the
 * floats and a few loads differ. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    Vec pos;
    u8 pad14[0x1E];
    u16 flags;
    u8 pad34[0xC];
    f32 time;
} Model;

typedef struct {
    u8 pad0[2];
    s16 index;
    s8 state;
    u8 pad5;
    s16 unk6;
    s16 flags;
    s8 unkA;
    u8 padB;
    s16 timer;
    s16 unkE;
    f32 speed;
    f32 velX;
    f32 velY;
    f32 velZ;
    s32 heading;
    Model *model;
    s32 unk28;
    s32 moving;
} Member;

extern s8 D_00238A88[];
extern s8 D_00238A90[];
extern s32 D_00238A9C;
extern void *D_00239884;
extern f32 D_00246CB0[];
extern Vec D_00246CD8[];
extern s32 D_00246D08;
extern void func_001CB8D8(Model *model, s32 motion, f32 time);
extern void func_001CB8E8(Model *model, s32 motion);
extern void func_001CB900(Model *model);
extern s32 func_001CBB58(void);
extern void func_001CDD18(Model *model, s32 from, s32 to, Vec *out, f32 fromArg, f32 toArg);
extern void *func_001CF4E8(void *trail, s32 back);
extern void func_001F78D0(Member *m, void *to, s32 flags, f32 time);
extern void func_001F7988(Member *m, void *to, s32 flags, f32 time);
extern void func_001F7C30(Vec *position, f32 time);
extern void func_00207688(s32 arg0, s32 arg1);
extern s32 func_00212DB8(void);
extern void func_00212DC8(s32 arg0, s32 arg1);
extern void func_00216848(Model *model, s32 arg1, s32 frame, f32 *out, f32 time);
extern f32 func_00216CF0(Model *model, s32 motion);
extern s32 func_00216D88(Model *model);

void func_001CDE88(Member *m, s32 order) {
    Vec at;
    Vec *p;
    Model *model;
    f32 angle;
    f32 s;
    f32 c;
    f32 d;
    f32 dist;
    f32 y;
    f32 low;
    f32 top;
    f32 zero;
    s32 which;
    switch (m->state) {
        case 0:
            m->velX = 0;
            m->velY = 0;
            m->velZ = 0;
            m->flags |= 0x40;
            m->flags &= ~0xC04;
            func_001CB8E8(m->model, 1);
        {
            f32 base = m->model->pos.y;
            f32 upper = D_00246CD8[0].y;
            f32 lower = D_00246CD8[1].y;
            double a;
            double b;
            d = upper - base;
            a = d;
            if (a < 0) {
                a = -a;
            }
            d = lower - base;
            b = d;
            if (b < 0) {
                b = -b;
            }
            if (a < b) {
                D_00238A9C = 1;
            } else {
                D_00238A9C = 0;
            }
        }
            m->state++;
            break;
        case 1:
            if (m->timer != 0) {
            m->timer--;
        } else {
            m->timer = 0;
            m->state++;
        }
            break;
        case 2:
            if (m->timer == 0) {
            angle = (D_00246D08 * 6.283184) * 0.0000152587890625;
            s = -(*(f32 (**)(f32))0x101978)(angle);
            c = -(*(f32 (**)(f32))0x10192C)(angle);
            if (D_00238A9C == 0) {
                func_00216848(m->model, 1, 8, D_00246CB0, 0.0f);
                which = 1;
                angle = D_00246CB0[2] - 40.0f;
            } else {
                angle = -40.0f;
                which = 0;
            }
            p = &D_00246CD8[which];
            at.x = p->x + (angle * s);
            at.y = p->y;
            at.z = p->z + (angle * c);
            func_001CB8E8(m->model, 2);
            func_001F78D0(m, &at, 0, 10.0f);
        }
            if (m->moving == 0) {
            m->timer = 0;
            m->state++;
            m->velX = 0;
            m->velY = 0;
            m->velZ = 0;
        } else {
            m->timer++;
        }
            break;
        case 3:
            m->flags &= 0xFF7F;
            m->heading = D_00246D08;
            m->state++;
            m->timer = 0;
        case 4:
            model = m->model;
            if (m->timer == 0) {
            if (D_00238A9C == 0) {
                func_001CB8E8(model, 8);
                model->time = 0;
                func_001CDD18(model, 1, 8, &at, model->time, model->time);
                model->pos.x -= at.x;
                model->pos.y -= at.y;
                model->pos.z -= at.z;
                if (order == 0) {
                    at.x = model->pos.x;
                    at.y = model->pos.y + 180.0f;
                    at.z = model->pos.z;
                    func_00212DC8(0, 1);
                    func_001F7C30(&at, 5.0f);
                }
            } else {
                func_001CB8E8(model, 5);
                model->time = 0;
            }
            model->flags &= 0xF7FF;
        }
            if (func_00216D88(model)) {
            if (order == 0) {
                func_00212DC8(0, 0);
            }
            m->timer = 0;
            m->state++;
        } else {
            m->timer++;
        }
            break;
        case 5:
            if (m->timer == 0) {
            m->unkE = 10;
            if (D_00238A9C == 0) {
                func_001CB8D8(m->model, 9, D_00238A90[m->index]);
            } else {
                func_001CB8D8(m->model, 6, D_00238A88[m->index]);
            }
            m->model->flags |= 0x800;
        }
            model = m->model;
            y = model->pos.y;
            low = D_00246CD8[1].y;
            do {
        }
        while (0);
            top = D_00246CD8[0].y;
            if (D_00238A9C == 0) {
            if (y == top) {
                m->state++;
                m->velY = 0;
                m->timer = 0;
                model->pos.y = top;
                break;
            }
            {
                d = top - y;
                if (d < (-10.0f)) {
                    d = -10.0f;
                }
                m->velY = d;
                m->speed = -d;
            }
        } else {
            func_001CDD18(model, 1, 7, &at, 0.0f, func_00216CF0(model, 7));
            {
                d = low - at.y;
                if (d <= y) {
                    m->state++;
                    m->velY = 0.0f;
                    m->timer = 0;
                    if (order == 0) {
                        at.x = at.x + model->pos.x;
                        at.y = at.y + (model->pos.y + 180.0f);
                        at.z = at.z + model->pos.z;
                        func_00212DC8(0, 1);
                        func_001F7C30(&at, 5.0f);
                    }
                    break;
                }
                d = d - y;
                if (d > 10.0f) {
                    d = 10.0f;
                }
                m->speed = d;
                do {
                }
                while (0);
                m->velY = d;
            }
        }
            m->timer++;
            break;
        case 6:
            m->model->flags &= 0xF7FF;
            if (m->timer == 0) {
            if (D_00238A9C == 0) {
                func_001CB8D8(m->model, 10, 0.0f);
            } else {
                func_001CB8D8(m->model, 7, 0.0f);
            }
        }
            if (func_00216D88(m->model)) {
            m->timer = 0;
            m->state++;
        } else {
            m->timer++;
        }
            break;
        case 7:
            model = m->model;
            if (m->timer == 0) {
            s32 heading;
            if (D_00238A9C == 0) {
                m->heading += 0x8000;
                heading = m->heading;
            } else {
                func_001CDD18(model, 1, 7, &at, 0.0f, model->time);
                model->pos.x += at.x;
                model->pos.y += at.y;
                model->pos.z += at.z;
                func_00212DC8(0, 0);
                heading = D_00246D08;
            }
            angle = (heading * 6.283184) * 0.0000152587890625;
            do {
            }
            while (0);
            s = (*(f32 (**)(f32))0x101978)(angle);
            c = (*(f32 (**)(f32))0x10192C)(angle);
            zero = 0.0f;
            func_001CB8D8(m->model, 2, zero);
            m->model->flags |= 0x800;
            if (order == 0) {
                m->flags |= 0x484;
                at.y = zero;
                at.x = (-s) * 10.0f;
                at.z = (-c) * 10.0f;
                func_001F7988(m, &at, 0, 20.0f);
            } else {
                void *to;
                m->flags |= 0x484;
                to = func_001CF4E8(D_00239884, order * 5);
                func_001CB8D8(m->model, 2, zero);
                func_001F78D0(m, to, 0, 10.0f);
            }
            m->unk28 = 0;
            m->timer++;
        } else {
            if ((m->timer == 8) && (order == 0)) {
                m->flags |= 0x800;
            }
            if (m->moving == 0) {
                do {
                }
                while (0);
                if (order == 0) {
                    m->flags |= 0x800;
                }
                func_00212DB8();
                m->velX = 0;
                m->flags &= ~0x40;
                m->velY = 0;
                m->velZ = 0;
                m->unk6 = 0;
                m->timer = 0;
                m->state = 0;
                m->unkA = 0;
                if (order == (func_001CBB58() - 1)) {
                    func_00207688(0, 0);
                }
            } else {
                m->timer++;
            }
        }
            break;
    }
    func_001CB900(m->model);
}
