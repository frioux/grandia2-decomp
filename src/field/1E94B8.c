#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccRot {
    s16 target;
    s16 ease;
    s16 id;
    s16 part;
    s16 last;
    s16 time;
    f32 to[3];
    s16 interval;
    u8 pad1A[2];
    f32 accel;
    s16 sound;
    u8 pad22[2];
    f32 from[3];
    s32 delta[3];
    s16 count;
} OccRot;

typedef struct RotModel {
    u8 pad0[0x14];
    s32 rot[3];
} RotModel;

typedef struct RotArea {
    u8 pad0[0x38];
    s32 rot[3];
} RotArea;

typedef struct RotChr {
    u8 pad0[0xC];
    RotModel *model;
    u8 pad10[0x14];
    s32 angle;
} RotChr;

typedef struct RotEnemy {
    u8 pad0[0x20];
    s32 angle;
    RotModel *model;
} RotEnemy;

typedef struct RotFlare {
    u8 pad0[0x10];
    f32 angle;
} RotFlare;

void *func_0020DD80(s32);
void *func_00216C98(void *, s32);
void func_001E72D8(void *, s32 *);
void func_001E7090(void *, s32 *);
void func_001E6B68(void *, s32 *);
void func_001E6920(void *, s32 *);
void func_001E6EE8(void *, f32 *);
void func_001E6778(void *, f32 *);
RotArea *func_001E1B18(s32);
RotChr *func_001D51C8(s32);
RotEnemy *func_0020D248(s16);
RotEnemy *func_001CEE38(s16);
RotFlare *func_0021F738(s16);
void func_00224BD8(s32);
void func_00224B10(s16 *, s16 *, f32 *, f32 *);
void func_00224BE8(f32 *);
void func_001F1F00(OccEntry *, f32 *);
void func_001E3F18(OccEntry *);

typedef f32 Vec4[4] __attribute__((aligned(16)));

static inline s32 DegToAng(f32 x) {
    return (s32)((double)x * 65536.0 / 360.0);
}

void func_001E94B8(OccEntry *o) {
    RotChr *c;
    OccRot *s = (OccRot *)((u8 *)(o) + 0x20);
    Vec4 v;
    Vec4 eye1;
    Vec4 at1;
    s16 cam1[2];
    Vec4 at2;
    s16 cam2[2];
    void *model;
    RotFlare *f;
    RotModel *m2;
    RotArea *a;
    f32 ang;
    s32 i;
    s32 k;

    switch (s->ease) {
    case 0:
        if (s->count > 0) {
            s->count--;
            o->timer++;
            break;
        }
        switch (((OccRot *)((u8 *)(o) + 0x20))->target) {
        case 0:
            if (o->flags & 0x100) {
                model = func_0020DD80(s->id);
                if (model == 0) {
                    return;
                }
                for (i = s->part; i <= s->last; i++) {
                    void *p = func_00216C98(model, i);
                    if (p != 0) {
                        func_001E72D8(p, (s32 *)v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta[k] != 0) {
                                ((s32 *)v)[k] += s->delta[k];
                            }
                        }
                        func_001E7090(p, (s32 *)v);
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                    void *n = func_0020DD80(s->id + i);
                    if (n != 0) {
                        func_001E6B68(n, (s32 *)v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta[k] != 0) {
                                ((s32 *)v)[k] += s->delta[k];
                            }
                        }
                        func_001E6920(n, (s32 *)v);
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i < s->last + 1; i++) {
                a = func_001E1B18(s->id + i);
                if (a != 0) {
                    for (k = 0; k < 3; k++) {
                        if (s->delta[k] != 0) {
                            a->rot[k] += s->delta[k];
                        }
                    }
                }
            }
            break;
        case 2:
            for (i = 0; i < s->last + 1; i++) {
                RotChr *c = func_001D51C8(s->id + i);
                RotModel *m = c->model;
                m->rot[0] += s->delta[0];
                c->angle += s->delta[1];
                m->rot[2] += s->delta[2];
            }
            break;
        case 3:
        case 4: {
            RotEnemy *e;
            RotModel *m;
            if (s->target == 3) {
                e = func_0020D248(s->id);
            } else {
                e = func_001CEE38(s->id);
            }
            if (e == 0) {
                goto fail;
            }
            m = e->model;
            m->rot[0] += s->delta[0];
            e->angle += s->delta[1];
            m->rot[2] += s->delta[2];
            break;
        }
        case 5:
            f = func_0021F738(s->id);
            if (f == 0) {
                goto fail;
            }
            f->angle = (f32)((double)f->angle + (double)s->delta[2] * 360.0 * (1.0 / 65536.0));
            break;
        case 6:
            func_00224BD8(0);
            func_00224B10(&cam1[0], &cam1[1], eye1, at1);
            ang = (double)*(s32 *)&s->to[2] * 360.0 * (1.0 / 65536.0);
            if (__builtin_fabsf(ang) >= 0.1) {
                eye1[3] += ang;
            }
            func_00224BE8(eye1);
            break;
        }
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        func_001F1F00(o, v);
        switch (((OccRot *)((u8 *)(o) + 0x20))->target) {
        case 0: {
            void *h = func_0020DD80(s->id);
            if (o->flags & 0x100) {
                func_001E6EE8(func_00216C98(h, s->part), v);
            } else {
                func_001E6778(h, v);
            }
            break;
        }
        case 1: {
            s32 *r;
            f32 *src;
            r = func_001E1B18(s->id)->rot;
            src = v;
            for (k = 0; k < 3; k++) {
                *r++ = (s32)((double)*src++ * 65536.0 / 360.0);
            }
            break;
        }
case 2: {
            RotChr *c = func_001D51C8(s->id);
            RotModel *m = c->model;
            m->rot[0] = (s32)((double)v[0] * 65536.0 / 360.0);
            c->angle = (s32)((double)v[1] * 65536.0 / 360.0);
            c->model->rot[2] = (s32)((double)v[2] * 65536.0 / 360.0);
            break;
        }
        case 3:
        case 4: {
            RotEnemy *e;
            RotModel *m;
            if (s->target == 3) {
                e = func_0020D248(s->id);
            } else {
                e = func_001CEE38(s->id);
            }
            m = e->model;
            m->rot[0] = (s32)((double)v[0] * 65536.0 / 360.0);
            e->angle = (s32)((double)v[1] * 65536.0 / 360.0);
            e->model->rot[2] = (s32)((double)v[2] * 65536.0 / 360.0);
            break;
        }
        case 5: {
            RotFlare *g = func_0021F738(s->id);
            if (g == 0) {
        fail:
                func_001E3F18(o);
                return;
            }
            g->angle += v[2];
            break;
        }
        case 6:
            func_00224B10(&cam2[0], &cam2[1], eye1, at2);
            if (__builtin_fabsf(s->to[2]) >= 0.1) {
                eye1[3] = v[2];
            }
            func_00224BE8(eye1);
            break;
        }
        break;
    }
}
