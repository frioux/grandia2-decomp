/* score 3755: a real version; the emitted vertex is copied through offsets, the disc steps the pointer. */
#include "common.h"

typedef struct {
    f32 w;
    f32 x, y, z;
    f32 u;
    f32 r, g, b;
    f32 cx, cy;
    u8 pad28[0x18];
} Vertex;

extern void func_0025F618();
extern f32 *func_0025DCA8(Vertex *, Vertex *, Vertex *, f32 *, f32, f32, f32, f32);

#define EMIT(tag, v)                 \
    {                                \
        f32 *p_ = &(v)->x;           \
        *(u32 *)out = (tag);         \
        out++;                       \
        *out++ = *p_++;              \
        *out++ = *p_++;              \
        *out++ = *p_++;              \
        *out++ = du + *p_++;         \
        *out++ = red * *p_++;        \
        *out++ = green * *p_;        \
        *out++ = blue * p_[1];       \
    }

/* Draw the strips of the list, leaving out the triangles that face away. */
f32 *func_00270EA0(s16 *list, Vertex *verts, s32 count, f32 *out, f32 du, f32 red, f32 green, f32 blue) {
    do {
        Vertex *a, *b, *c;
        f32 sign;
        s32 open;
        s32 n;

        n = *list++;
        sign = 1.0f;
        a = &verts[*list++];
        func_0025F618(a);
        if (n < 0) {
            sign = -sign;
            n = -n;
        }
        count--;
        b = &verts[*list++];
        func_0025F618(b);
        n -= 2;
        open = 0;
        do {
            f32 area;
            s32 clip;

            c = &verts[*list++];
            func_0025F618(c);
            clip = 0;
            if (a->w <= 1.0f || b->w <= 1.0f || c->w <= 1.0f) {
                area = 1.0f;
                clip = 1;
            } else {
                area = ((b->x - a->x) * (c->y - b->y) - (b->y - a->y) * (c->x - b->x)) * sign;
            }
            if (area < 0.0f) {
                if (open == 0) {
                    EMIT(0xE0000000, a);
                    open = 1;
                }
                open++;
                EMIT(0xE0000000, b);
            } else {
                if (open != 0) {
                    open = 0;
                    EMIT(0xF0000000, b);
                }
                if (clip != 0) {
                    if (a->w > 1.0f || b->w > 1.0f || c->w > 1.0f) {
                        if ((c->cx * (b->w * a->cy - b->cy * a->w) + c->cy * (b->cx * a->w - b->w * a->cx)
                                + c->w * (b->cy * a->cx - b->cx * a->cy)) * sign < 0.0f) {
                            out = func_0025DCA8(a, b, c, out, du, red, green, blue);
                        }
                    }
                }
            }
            a = b;
            sign = -sign;
            b = c;
            func_0025F618(list + 1);
        } while (--n != 0);
        if (open != 0) {
            EMIT(0xF0000000, c);
        }
    } while (count != 0);
    return out;
}
