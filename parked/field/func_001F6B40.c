/* score 210. The colour bytes are loaded in another order. */
#include "common.h"

typedef union Color {
    u32 w;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } c;
} Color;

typedef struct Fade {
    Color color;
    f32 level;
    s16 frames;
} Fade;

typedef struct Task {
    u8 unk0[3];
    s8 kind;
    s8 state;
    u8 pad5[7];
    Fade fade;
} Task;

void func_00222500(u32, f32);
void func_00222518(Color *, f32 *);

/* One frame of changing the light's colour or strength over some frames. */
void func_001F6B40(Task *o) {
    Fade *d = &o->fade;
    Color cur;
    f32 level;

    switch (o->kind) {
    case 0:
        o->state = 3;
        break;
    case 1: {
        s32 n = d->frames;

        if (n == 0) {
            func_00222518(&cur, &level);
            func_00222500(o->fade.color.w, level);
            o->state = 3;
        } else {
            func_00222518(&cur, &level);
            cur.w = ((u8)(cur.c.b + (o->fade.color.c.b - cur.c.b) / n) << 16)
                    | ((u8)(cur.c.g + (o->fade.color.c.g - cur.c.g) / n) << 8)
                    | (u8)(cur.c.r + (o->fade.color.c.r - cur.c.r) / n);
            func_00222500(cur.w, level);
            d->frames--;
        }
        break;
    }
    case 2:
        if (d->frames == 0) {
            func_00222518(&cur, &level);
            func_00222500(cur.w, d->level);
            o->state = 3;
        } else {
            func_00222518(&cur, &level);
            level += (d->level - level) / d->frames;
            func_00222500(cur.w, level);
            d->frames--;
        }
        break;
    }
}
