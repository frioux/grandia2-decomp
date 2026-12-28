#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccScale {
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
    f32 delta[3];
    s16 count;
} OccScale;

typedef union VecU {
    f32 f[3];
    s16 h[6];
} VecU;

typedef struct ScaleArea {
    u8 pad0[0x44];
    f32 scale[3];
} ScaleArea;

typedef struct ScaleFlare {
    u8 pad0[0xC];
    f32 scale;
} ScaleFlare;

void *func_0020DD80(s32);
void *func_00216C98(void *, s32);
void func_001E72F8(void *, f32 *);
void func_001E70B0(void *, f32 *);
void func_001E6B88(void *, f32 *);
void func_001E6940(void *, f32 *);
ScaleArea *func_001E1B18(s32);
ScaleFlare *func_0021F738(s16);
void func_001F1F00(OccEntry *, f32 *);

typedef f32 Vec4[4] __attribute__((aligned(16)));

void func_001EA528(OccEntry *o) {
    OccScale *s = (OccScale *)((u8 *)(o) + 0x20);
    Vec4 v;
    void *model;
    ScaleArea *a;
    ScaleFlare *f;
    s32 i;
    s32 k;

    switch (s->ease) {
    case 0:
        if (s->count > 0) {
            s->count--;
            o->timer++;
            break;
        }
        switch (((OccScale *)((u8 *)(o) + 0x20))->target) {
        case 0:
            if (o->flags & 0x100) {
                model = func_0020DD80(s->id);
                if (model == 0) {
                    return;
                }
                for (i = s->part; i <= s->last; i++) {
                    void *p = func_00216C98(model, i);
                    if (p != 0) {
                        func_001E72F8(p, v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta[k] != 0.0f) {
                                v[k] += s->delta[k];
                            }
                        }
                        func_001E70B0(p, v);
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                    void *n = func_0020DD80(s->id + i);
                    if (n != 0) {
                        func_001E6B88(n, v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta[k] != 0.0f) {
                                v[k] += s->delta[k];
                            }
                        }
                        func_001E6940(n, v);
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i < s->last + 1; i++) {
                a = func_001E1B18(s->id + i);
                if (a != 0) {
                    a->scale[0] += s->delta[0];
                    a->scale[1] += s->delta[1];
                    a->scale[2] += s->delta[2];
                }
            }
            /* no break, as in the original */
        case 2:
            f = func_0021F738(s->id);
            f->scale += s->delta[0];
            break;
        }
        for (k = 0; k < 3; k++) {
            VecU *d = (VecU *)s->delta;
            if (d->f[k] != 0.0f) {
                d->f[k] += s->accel;
            }
        }
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        func_001F1F00(o, v);
        switch (((OccScale *)((u8 *)(o) + 0x20))->target) {
        case 0: {
            void *h = func_0020DD80(s->id);
            if (o->flags & 0x100) {
                func_001E70B0(func_00216C98(h, s->part), v);
            } else {
                func_001E6940(h, v);
            }
            break;
        }
        case 1:
            {
                f32 *d = func_001E1B18(s->id)->scale;
                f32 *src = v;
                *d++ = *src++;
                *d++ = *src++;
                *d++ = *src++;
            }
            break;
        case 2:
            f = func_0021F738(s->id);
            f->scale = v[0];
            break;
        }
        break;
    }
}
