/* Parked: score 975. Register choice in the ring loops, the loop test of k, the vertex add. */
#include "common.h"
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

extern Trail00130658 *D_16F2E8[];
extern void *func_0010F410(s32);
extern void BattleFree(void *);

#define PUSH (*(void (**)(void)) 0x10087C)
#define UNIT (*(void (**)(s32)) 0x100A98)
#define POP (*(void (**)(void)) 0x10080C)
#define ROTY (*(void (**)(s32, s32)) 0x100924)
#define ROTX (*(void (**)(s32, s32)) 0x10091C)
#define TURN (*(void (**)(s32, Vec00130658 *, Vertex00130658 *)) 0x100414)
#define DRAW (*(void (**)(Vertex00130658 *, s32)) 0x1005F8)
#define SQRT (*(f32 (**)(f32)) 0x100A4C)
#define ATAN2 (*(f32 (**)(f32, f32)) 0x10190C)
#define ASIN (*(f32 (**)(f32)) 0x101904)
#define COS (*(f32 (**)(s32)) 0x100A44)
#define SIN (*(f32 (**)(s32)) 0x100598)

#define SAMPLE(s, n) s = (Sample00130658 *) ((n) * 24 + (s32) trail->samples)
static inline void Add(Vertex00130658 *d, Vec00130658 *p) {
    d->x += p->x;
    d->y += p->y;
    d->z += p->z;
}
#define ADD(v, sample) Add(v, &sample->position)
void func_00130658(void) {
    Vec00130658 point;
    Vec00130658 ring;
    s32 yaw;
    s32 flip;
    s32 i;
    s32 j;
    s32 k;
    s32 index;
    Trail00130658 *trail;
    Vertex00130658 *vertices;
    Vertex00130658 *v;
    Sample00130658 *sample;
    Colour00130658 first;
    Colour00130658 colour;
    f32 t;
    f32 radius;
    s32 angle;
    s32 sides;

    for (i = 0; i < 16; i++) {
        trail = D_16F2E8[i];
        if (trail == NULL) {
            continue;
        }
        yaw = 0;
        flip = 0;
        vertices = func_0010F410((trail->sides + 1) << 5);
        PUSH();
        UNIT(0);
        SAMPLE(sample, trail->head);
        if (SQRT(sample->direction.x * sample->direction.x + sample->direction.z * sample->direction.z) >= 1.0f) {
            SAMPLE(sample, trail->head);
            yaw = ATAN2(sample->direction.x, sample->direction.z) * 65536.0 / 6.283184;
        }
        ROTY(0, yaw);
        ROTX(0, ASIN(trail->samples[trail->head].direction.y) * 65536.0 / 6.283184);
        first = trail->colour;
        first.c.a = first.c.a * *trail->alpha;
        point.y = 0.0f;
        for (j = sides = trail->sides; j >= 0; j--) {
            point.x = (f32) trail->radius * COS((j << 16) / trail->sides);
            point.z = (f32) trail->radius * SIN((j << 16) / trail->sides);
            v = &vertices[j * 2];
            TURN(0, &point, v);
            SAMPLE(sample, trail->head);
            v->colour = first.all;
            ADD(v, sample);
        }
        POP();
        for (k = 1; k < trail->count; k++) {
            PUSH();
            UNIT(0);
            index = trail->head - k;
            if (index < 0) {
                index += trail->size;
            }
            SAMPLE(sample, index);
            if (SQRT(sample->direction.x * sample->direction.x + sample->direction.z * sample->direction.z) >= 1.0f) {
                s32 turn = ATAN2(trail->samples[index].direction.x, trail->samples[index].direction.z) * 65536.0 / 6.283184;

                if (((turn - yaw + 0x4000) & 0xFFFF) > 0x7FFF) {
                    flip ^= 0x8000;
                }
                yaw = turn;
            }
            ROTY(0, yaw);
            ROTX(0, ASIN(trail->samples[index].direction.y) * 65536.0 / 6.283184);
            t = (f32) k / (f32) (trail->count - 1);
            colour.c.a = ((trail->end_colour.c.a - trail->colour.c.a) * t + trail->colour.c.a) * *trail->alpha;
            colour.c.r = (trail->end_colour.c.r - trail->colour.c.r) * t + trail->colour.c.r;
            colour.c.g = (trail->end_colour.c.g - trail->colour.c.g) * t + trail->colour.c.g;
            colour.c.b = (trail->end_colour.c.b - trail->colour.c.b) * t + trail->colour.c.b;
            radius = (trail->end_radius - trail->radius) * t + trail->radius;
            ring.y = 0.0f;
            for (j = trail->sides; j >= 0; j--) {
                angle = (j << 16) / trail->sides;
                ring.x = radius * COS(angle + flip);
                angle = (j << 16) / trail->sides;
                ring.z = radius * SIN(angle + flip);
                v = &vertices[j * 2] + (k & 1);
                TURN(0, &ring, v);
                index = trail->head - k;
                sample = &trail->samples[index];
                if (index < 0) {
                    sample = &trail->samples[index + trail->size];
                }
                v->colour = colour.all;
                ADD(v, sample);
            }
            POP();
            DRAW(vertices, (trail->sides + 1) << 1);
        }
        BattleFree(vertices);
    }
}
