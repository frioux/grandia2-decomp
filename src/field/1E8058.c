#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccMove {
    s16 target;
    s16 ease;
    s16 id;
    s16 part;
    s16 unk8;
    s16 time;
    f32 to[3];
    s16 frames;
    u8 pad1A[6];
    s16 sound;
    u8 pad22[2];
    f32 from[3];
    f32 delta[3];
    s16 count;
} OccMove;

typedef struct MovePos {
    u8 pad0[8];
    f32 pos[3];
} MovePos;

typedef struct MoveArea {
    u8 pad0[0x10];
    MovePos *model;
} MoveArea;

typedef struct MoveFlare {
    u8 pad0[0x14];
    f32 x;
    f32 y;
} MoveFlare;

typedef struct MoveCam {
    s16 a;
    s16 b;
} MoveCam;

void *func_0020DD80(s16);
void *func_00216C98(void *, s16);
void func_001E70E0(void *, f32 *);
void func_001E6970(void *, f32 *);
void *func_001E1B18(s16);
void func_001E7890(void *, f32 *);
void *func_0021A488(s16);
void func_001E79F0(void *, f32 *);
MoveFlare *func_0021F738(s16);
MoveArea *func_001F3BD0(s16);
void func_001E3F18(OccEntry *);
void func_00224BD8(s32);
void func_00224B10(s16 *, s16 *, f32 *, f32 *);
s32 SndAlloc(s16);
void SndPlay(s32, s16);

void func_001E8058(OccEntry *o) {
    OccMove *s = (OccMove *)((u8 *)(o) + 0x20);
    void *m;
    MovePos *p;
    MoveFlare *f;
    MoveArea *a;

    o->timer = s->time;
    switch (s->ease) {
    case 0:
        s->delta[0] = s->to[0];
        s->delta[1] = s->to[1];
        s->delta[2] = s->to[2];
        s->count = s->frames;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        switch (((OccMove *)((u8 *)(o) + 0x20))->target) {
        case 0:
            m = func_0020DD80(s->id);
            if (m == 0) {
                goto fail;
            }
            if (o->flags & 0x100) {
                void *part = func_00216C98(m, s->part);
                if (part == 0) {
                    goto fail;
                }
                func_001E70E0(part, s->from);
            } else {
                func_001E6970(m, s->from);
            }
            break;
        case 1: {
            void *e = func_001E1B18(s->id);
            if (e == 0) {
                goto fail;
            }
            func_001E7890(e, s->from);
            break;
        }
        case 3: {
            void *l = func_0021A488(s->id);
            if (l == 0) {
                goto fail;
            }
            func_001E79F0(l, s->from);
            break;
        }
        case 4:
            f = func_0021F738(s->id);
            if (f == 0) {
                goto fail;
            }
            s->from[0] = f->x;
            s->from[1] = f->y;
            s->from[2] = 0;
            break;
        case 5:
            a = func_001F3BD0(s->id);
            if (a == 0) {
        fail:
                func_001E3F18(o);
                return;
            }
            p = a->model;
            s->from[0] = p->pos[0];
            s->from[1] = p->pos[1];
            s->from[2] = p->pos[2];
            break;
        case 6: {
            f32 v[4];
            f32 w[4];
            s16 cam[2];
            func_00224BD8(0);
            func_00224B10(&cam[0], &cam[1], v, w);
            s->from[0] = v[0];
            s->from[1] = v[1];
            s->from[2] = v[2];
            break;
        }
        case 7: {
            f32 v[4];
            f32 w[4];
            s16 cam[2];
            func_00224BD8(1);
            func_00224B10(&cam[0], &cam[1], v, w);
            s->from[0] = w[0];
            s->from[1] = w[1];
            s->from[2] = 0;
            break;
        }
        }
        s->delta[0] = s->to[0] - s->from[0];
        s->delta[1] = s->to[1] - s->from[1];
        s->delta[2] = s->to[2] - s->from[2];
        s->count = 0;
        break;
    }
    if (s->sound > 0) {
        SndPlay(SndAlloc(s->sound), s->sound);
    }
}
