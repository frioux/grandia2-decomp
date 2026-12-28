/* Score 1255: walks the party along the leader's trail. Structure matches; the
 * registers of dx/dz and of the two loop counters, and a few orderings,
 * differ. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    s32 floor;
    f32 length;
} Point;
typedef struct  {
    s32 head;
    u32 count;
} Trail;
typedef struct  {
    u8 pad0[1];
    u8 flags;
    u8 pad2[0x42];
    Trail *trail;
} Party;
typedef struct  {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[0x24];
    s16 floor;
} Model;
typedef struct  {
    u8 pad0[6];
    s16 kind;
    u16 flags;
    s8 place;
    u8 padB[5];
    f32 speed;
    f32 step[3];
    s32 heading;
    Model *model;
} Member;
extern Party *func_001CBB48(void);
extern s16 func_001CBB58(void);
extern Member *func_001CEE38(s32 index);
extern Point *func_001CF4E8(Trail *trail, s32 back);
extern f32 func_001CF528(Trail *trail, s32 from, s32 to);
extern f32 func_001CC380(Trail *trail, s32 back, f32 *pos);
extern void func_001CF5F0(Trail *trail, f32 *pos, s32 floor);
extern void func_001CD670(s32 pad, void *arg1);
extern void func_001CDE88(Member *m, s32 order);
extern void func_001CCE50(Member *m);
extern void func_001CD188(Member *m);
extern void func_001CD498(s32 arg0);
extern s32 func_0020D248(s32 arg0);
extern u8 D_00239DB8[];
extern s32 gFieldPad;
extern Party *D_00246D60;

void func_001CC400(Party *arg0) {
    s32 count;
    s32 state;
    s32 moving;
    Member *m;
    Point *p;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 px;
    f32 py;
    f32 pz;
    f32 gap;
    f32 spacing;
    f32 dist;
    f32 move;
    s32 i;
    s32 order;
    s32 place;
    Trail *trail;
    moving = 0;
    D_00246D60 = func_001CBB48();
    count = func_001CBB58();
    m = func_001CEE38(0);
    if ((m != 0) && (m->flags & 2)) {
        switch (m->kind) {
            case 0:
            case 3:
            case 4:
                func_001CD670(gFieldPad, D_00239DB8);
                break;
            case 2:
                func_001CDE88(m, 0);
                break;
        }
        func_001CCE50(m);
        if (m->model->floor == 4) {
            state = 4;
            arg0->flags |= 3;
        }
        p = func_001CF4E8(D_00246D60->trail, 0);
        dy = p->y - m->model->pos[1];
        dx = p->x - m->model->pos[0];
        dz = p->z - m->model->pos[2];
        (*((f32 (**)(f32)) 0x101994))((dx * dx) + (dz * dz));
        if ((D_00246D60->flags & 1) || (m->speed >= 0.1f)) {
            func_001CF5F0(D_00246D60->trail, m->model->pos, m->model->floor);
            moving = 1;
        }
    }
    gap = 100.0f;
    if (m->speed >= 20.0f) {
        gap = 150.0f;
    }
    order = 1;
    do {
    }
    while (0);
    spacing = gap;
    for (i = 1; i < count; i++) {
        m = func_001CEE38(i);
        if ((m != 0) && (m->flags & 2)) {
            switch (m->kind) {
                case 0:
                case 3:
                case 4:
                    if (D_00246D60->flags & 1) {
                    place = m->place;
                    order++;
                    p = func_001CF4E8(D_00246D60->trail, place);
                    dx = p->x - m->model->pos[0];
                    dy = p->y - m->model->pos[1];
                    dz = p->z - m->model->pos[2];
                } else {
                    place = m->place;
                    place += moving;
                    trail = D_00246D60->trail;
                    dist = func_001CF528(trail, 0, place);
                    dist += func_001CC380(trail, place, m->model->pos);
                    dist -= gap;
                    do {
                    }
                    while (0);
                    move = m->speed;
                    if (dist <= 0.0f) {
                        move *= 0.5f;
                        if (move < 0.1f) {
                            move = 0.0f;
                        }
                        dz = (dx = (dy = 0.0f));
                    } else
                        if (dist < move) {
                        move = dist;
                    } else
                        if (!(__builtin_fabsf(dist - move) < 10.0f)) {
                        move += 10.0f;
                    } else {
                        move = dist;
                    }
                    if (!(dist <= 0.0f)) {
                        p = func_001CF4E8(D_00246D60->trail, place);
                        px = p->x;
                        pz = p->z;
                        py = p->y;
                        dx = px - m->model->pos[0];
                        dy = py - m->model->pos[1];
                        dz = pz - m->model->pos[2];
                        dist = (*((f32 (**)(f32)) 0x101994))((dx * dx) + (dz * dz));
                        if (dist < 0.1f) {
                            if ((--place) == 0) {
                                goto next;
                            }
                            p = func_001CF4E8(D_00246D60->trail, place);
                            px = p->x;
                            pz = p->z;
                            py = p->y;
                            dx = px - m->model->pos[0];
                            dy = py - m->model->pos[1];
                            dz = pz - m->model->pos[2];
                            dist = (*((f32 (**)(f32)) 0x101994))((dx * dx) + (dz * dz));
                        }
                        if (dist <= move) {
                            move -= dist;
                            if ((--place) != 0) {
                                gap += spacing;
                                order++;
                                do {
                                    p = func_001CF4E8(D_00246D60->trail, place);
                                    dx = p->x - px;
                                    dz = p->z - pz;
                                    dy = p->y - py;
                                    dist = (*((f32 (**)(f32)) 0x101994))((dx * dx) + (dz * dz));
                                    if (move < dist) {
                                        break;
                                    }
                                    do {
                                        px = p->x;
                                    }
                                    while (0);
                                    move -= dist;
                                    pz = p->z;
                                    py = p->y;
                                }
                                while ((--place) != 0);
                            } else {
                                gap += spacing;
                                order++;
                            }
                            if (!(dist < 0.01f)) {
                                dist = move / dist;
                                dz *= dist;
                                dx *= dist;
                                dy *= dist;
                                pz += dz;
                                px += dx;
                                py += dy;
                                dz = pz - m->model->pos[2];
                                dx = px - m->model->pos[0];
                                dy = py - m->model->pos[1];
                            } else {
                                dy = 0.0f;
                                if (!moving) {
                                    place--;
                                }
                                dz = (dx = dy);
                            }
                        } else {
                            if (!(dist < 0.01f)) {
                                dist = move / dist;
                                order++;
                                gap += spacing;
                                dz *= dist;
                                dy *= dist;
                                dx *= dist;
                            } else {
                                if (!moving) {
                                    place--;
                                }
                                do {
                                }
                                while (0);
                                dy = 0.0f;
                                gap += spacing;
                                order++;
                                dz = (dx = dy);
                            }
                        }
                    } else {
                        next:
                        gap += spacing;
                        order++;
                    }
                    if (place < 0) {
                        place = 0;
                    }
                }
                    if (place >= 0x80) {
                    place = 0x7F;
                }
                    if (p->floor == 4) {
                    state = 4;
                }
                    m->place = place;
                    m->step[0] = dx;
                    m->step[1] = dy;
                    m->step[2] = dz;
                    break;
                case 2:
                    func_001CDE88(m, order);
                    order++;
                    break;
                default:
                    order++;
                    break;
            }
            func_001CD188(m);
        }
    }
    do {
        if ((arg0->flags & 2) && (state != 4)) {
            arg0->flags &= 0xFC;
        }
    }
    while (0);
    func_001CD498(func_0020D248(9));
}
