/* Score 80: right length; registers, operands or order differ. */
#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
    s32 ang[3];
} Model001D79E8;

typedef struct {
    u8 pad0[0x24];
    Model001D79E8 *model;
} Chr001D79E8;

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u16 flags;
    u8 padA[2];
    Model001D79E8 *model;
    u8 pad10[4];
    f32 unk14, unk18, unk1C, unk20;
    s32 value;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    s32 angle;
    f32 pos[3];
    s8 area;
    s8 state;
    u8 pad46[2];
    s16 timer;
    u8 pad4A[0x56];
    struct {
        u16 unk0;
        s16 count;
    } *motions[4];
} Act001D79E8;

extern Chr001D79E8 *func_001CEE38(s32 index);
extern void func_001DA4A8(f32 *out, f32 dist, f32 pitch, f32 yaw);
extern s32 func_001D9AA8(Act001D79E8 *o, f32 *pos, s32 arg2, s32 arg3);

extern s32 func_001D9F08(Act001D79E8 *o, f32 *pos, s32 arg2);
extern void func_001D5068(Act001D79E8 *o, s32 motion, f32 *pos);

#define DIFF_TO(r, a, b) \
    if ((b) >= 0) { \
        if ((a) >= 0) { r = (a) - (b); } else { r = -(__builtin_fabsf(a) + (b)); } \
    } else { \
        if ((a) >= 0) { r = (a) + __builtin_fabsf(b); } else { r = (a) - (b); } \
    }
#define DIFF(a, b) ((b) >= 0 ? ((a) >= 0 ? (a) - (b) : -(__builtin_fabsf(a) + (b))) : ((a) >= 0 ? (a) + __builtin_fabsf(b) : (a) - (b)))

s32 func_001D79E8(void *arg0, Act001D79E8 *o, s32 mode, s32 arg3) {
    f32 d[4];
    f32 v[4];
    f32 unused[4];
    s32 motion;
    f32 len;
    f32 y;
    f32 n;
    f32 t;
    s32 r;
    Model001D79E8 *m;

    if (o->state != 4) {
        o->state = 4;
        o->unk28 = 0;
        o->unk30 = 0;
        o->unk1C = o->unk2C = (arg3 << 1) + 0x40;
        motion = mode;
        switch (motion) {
        case 7:
            if (o->motions[o->area]->count == 0) {
                motion = 1;
            } else {
                motion = (*(s32 (**)(void))0x101970)() % o->motions[o->area]->count + 1;
            }
            break;
        case 8:
            motion = func_001D9F08(o, v, 0);
            break;
        case 9:
            motion = func_001D9F08(o, v, 1);
            break;
        }
        func_001D5068(o, motion, o->pos);
        m = o->model;
        d[0] = o->pos[0] - m->pos[0];
        d[1] = 0;
        d[2] = o->pos[2] - m->pos[2];
        len = (*(f32 (**)(f32))0x100A4C)(__builtin_fabsf(d[0]) * __builtin_fabsf(d[0])
                                        + __builtin_fabsf(d[2]) * __builtin_fabsf(d[2]));
        DIFF_TO(d[1], o->pos[1], o->model->pos[1]);
        t = 16.333334f;
        if (__builtin_fabsf(d[1]) > t) {
            v[1] = o->unk1C;
            y = o->model->pos[1];
            n = o->unk2C / t;
            while (v[1] > 16.333334f) {
                y += v[1];
                v[1] -= 16.333334f;
            }
            v[0] = 0;
            if (o->pos[1] < y) {
                v[0] = DIFF(o->pos[1], y);
                v[0] = __builtin_fabsf(v[0]);
            }
            //{
            for (t = 0; v[0] > 16.333334f; t += 1.0f) {
                v[0] -= (t + 1.0f) * 16.333334f;
            }
            //|
            t = 0;
            if (v[0] > 16.333334f) {
                do {
                    t += 1.0f;
                    v[0] -= t * 16.333334f;
                } while (v[0] > 16.333334f);
            }
            //|
            {
                f32 h = v[0];

                t = 0;
                while (h > 16.333334f) {
                    t += 1.0f;
                    v[0] = h = h - t * 16.333334f;
                }
            }
            //|
            for (t = 0; 16.333334f < v[0];) {
                t += 1.0f;
                v[0] -= t * 16.333334f;
            }
            //}
            if (d[1] > 0) {
                o->unk28 = len / (n + t - 1.0f);
            } else {
                o->unk28 = len / (n + t - 1.0f);
            }
        } else {
            n = o->unk2C / t * 2.0f;
            o->unk28 = len / n;
        }
        o->unk28 = __builtin_fabsf(o->unk28);
        o->flags = (o->flags & 0xFBFF) | 0x2000;
    } else {
        o->flags |= 0x400;
    }
    if (o->flags & 0x2000) {
        r = func_001D9AA8(o, o->pos, __builtin_fabsf(o->unk28), 1);
        if (r == 0) {
            r = 1;
            o->flags = (o->flags & 0xDFFF) | 0x400;
            o->unk6 &= 0xFFFD;
        }
    } else {
        r = func_001D9AA8(o, o->pos, __builtin_fabsf(o->unk28), 1);
    }
    o->angle = o->value * 360.0 / 65536.0;
    return r;
}
