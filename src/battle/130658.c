#include "common.h"
#include "slots.h"
#pragma oldas

typedef struct {
    f32 x, y, z;
} Vec00130658;

typedef struct {
    Vec00130658 position;       /* +0x0 */
    Vec00130658 direction;      /* +0xC */
} Sample00130658;

typedef struct {
    f32 x, y, z;
    u32 colour;
} Vertex00130658;

typedef union {
    u32 all;
    struct {
        u8 b, g, r, a;
    } c;
} Colour00130658;

typedef struct {
    s32 unk0;
    f32 *alpha;                 /* +0x4 */
    s32 unk8;
    Sample00130658 *samples;    /* +0xC */
    s32 head;                   /* +0x10 */
    s32 size;                   /* +0x14 */
    s32 count;                  /* +0x18 */
    s32 sides;                  /* +0x1C */
    s32 radius;                 /* +0x20 */
    s32 end_radius;             /* +0x24 */
    Colour00130658 colour;      /* +0x28 */
    Colour00130658 end_colour;  /* +0x2C */
} Trail00130658;

extern Trail00130658 *D_0016F2E8[];
extern void *func_0010F410(s32);
extern void BattleFree(void *);

#define PUSH (*(void (**)(void)) njPushMatrixExSlot)
#define ROTY (*(void (**)(s32, s32)) njRotateYSlot)
#define TURN (*(void (**)(s32, Vec00130658 *, Vertex00130658 *)) njCalcPointSlot)
#define DRAW (*(void (**)(Vertex00130658 *, s32)) njDrawPolygon3DExSetDataSlot)

/* Adds a point to another, axis by axis. */
#define ADD_POINT(to, from) \
    *to++ += *from++;       \
    *to++ += *from++;       \
    *to++ += *from++

#define SAMPLE(s, n) s = (Sample00130658 *)((n) * 24 + (s32)trail->samples)
#define POP (*(s32 (**)(void)) njPopMatrixExSlot)

/* Draws the trails: a tube through each one's samples, thinning and fading
   from the newest to the oldest. */
void func_00130658(void) {
    Vec00130658 point;
    Vec00130658 ring;
    s32 yaw;
    s32 flip;
    s32 i;
    s32 j;
    s32 j_b;
    s32 k;
    s32 index;
    Trail00130658 *trail;
    Vertex00130658 *vertices;
    Vertex00130658 *v;
    Vertex00130658 *v_b;
    s32 index_b;
    Sample00130658 *sample;
    Colour00130658 first;
    Colour00130658 colour;
    f32 t;
    f32 radius;
    s32 angle;
    s32 sides;
    Sample00130658 *samples;
    f32 *to;
    f32 *to_b;
    f32 *walk;
    f32 *walk2;

    for (i = 0; i < 16; i++) {
        trail = D_0016F2E8[i];
        if (trail == NULL) {
            continue;
        }
        yaw = 0;
        flip = 0;
        vertices = func_0010F410((trail->sides + 1) << 5);
        PUSH();
        njUnitMatrix(0);
        SAMPLE(sample, trail->head);
        if (njSqrt(sample->direction.x * sample->direction.x + sample->direction.z * sample->direction.z)
            >= 1.0f) {
            SAMPLE(sample, trail->head);
            yaw = atan2f(sample->direction.x, sample->direction.z) * 65536.0 / 6.283184;
        }
        ROTY(0, yaw);
        njRotateX(0, acosf(trail->samples[trail->head].direction.y) * 65536.0 / 6.283184);
        first = trail->colour;
        first.c.a = first.c.a * *trail->alpha;
        point.y = 0.0f;
        for (j_b = sides = trail->sides; j_b >= 0; j_b--) {
            point.x = (f32)trail->radius * njSin((j_b << 16) / trail->sides);
            point.z = (f32)trail->radius * njCos((j_b << 16) / trail->sides);
            v_b = &vertices[j_b * 2];
            TURN(0, &point, v_b);
            walk = (f32 *)&trail->samples[trail->head];
            to = &v_b->x;
            v_b->colour = first.all;
            ADD_POINT(to, walk);
        }
        POP();
        for (k = 1; k < trail->count; k++) {
            PUSH();
            njUnitMatrix(0);
            index = trail->head - k;
            if (index < 0) {
                index += trail->size;
            }
            SAMPLE(sample, index);
            if (njSqrt(sample->direction.x * sample->direction.x + sample->direction.z * sample->direction.z)
                >= 1.0f) {
                s32 turn = atan2f(trail->samples[index].direction.x, trail->samples[index].direction.z) * 65536.0 / 6.283184;

                if (((turn - yaw + 0x4000) & 0xFFFF) > 0x7FFF) {
                    flip ^= 0x8000;
                }
                yaw = turn;
            }
            ROTY(0, yaw);
            njRotateX(0, acosf(trail->samples[index].direction.y) * 65536.0 / 6.283184);
            t = (f32)k / (f32)(trail->count - 1);
            colour.c.a = ((trail->end_colour.c.a - trail->colour.c.a) * t + trail->colour.c.a) * *trail->alpha;
            colour.c.r = (trail->end_colour.c.r - trail->colour.c.r) * t + trail->colour.c.r;
            colour.c.g = (trail->end_colour.c.g - trail->colour.c.g) * t + trail->colour.c.g;
            colour.c.b = (trail->end_colour.c.b - trail->colour.c.b) * t + trail->colour.c.b;
            radius = (trail->end_radius - trail->radius) * t + trail->radius;
            ring.y = 0.0f;
            for (j = trail->sides; j >= 0; j--) {
                angle = (j << 16) / trail->sides;
                ring.x = radius * njSin(angle + flip);
                angle = (j << 16) / trail->sides;
                ring.z = radius * njCos(angle + flip);
                v = &vertices[j * 2] + (k & 1);
                TURN(0, &ring, v);
                samples = trail->samples;
                index_b = trail->head - k;
                walk2 = (f32 *)(index_b >= 0 ? &samples[index_b] : &samples[index_b + trail->size]);
                to_b = &v->x;
                v->colour = colour.all;
                ADD_POINT(to_b, walk2);
            }
            POP();
            DRAW(vertices, (trail->sides + 1) << 1);
        }
        BattleFree(vertices);
    }
}
