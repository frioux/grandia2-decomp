/* Parked: score 7776, 56 bytes longer. Draws the gate's beams; real C, register and stack choices differ. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Vertex;

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 unk0[4];
    struct Vec *position;
    s32 radius;
    f32 scale;
    f32 alpha;
} Ring;

typedef struct {
    u8 unk0[0x80];
    f32 x;
    u8 unk84[4];
    f32 z;
} Unit;

typedef struct {
    u8 unk0[0x18];
    Unit *unit;
    u8 unk1C[0x5C];
    Ring ring;
} Gate;

extern Gate *D_001703A0;
extern s32 D_00161880;
extern u32 __fixunssfsi(f32);
extern double D_00168DF0;

#define Begin (*(void (**)(void))0x10087C)
#define SetOrigin (*(void (**)(s32, f32, f32, f32))0x100A74)
#define SetYaw (*(void (**)(s32, s32))0x100924)
#define Atan2 (*(f32 (**)(f32, f32))0x10190C)
#define Sqrt (*(f32 (**)(f32))0x100A4C)
#define Cos (*(f32 (**)(s32))0x100A44)
#define Sin (*(f32 (**)(s32))0x100598)
#define SetState (*(void (**)(s32, s32))0x100588)
#define SetDepth (*(void (**)(s32))0x1005FC)
#define Draw (*(void (**)(Vertex *, s32))0x1005F8)
#define EndBlend (*(void (**)(void))0x1005F4)
#define End (*(void (**)(void))0x10080C)

#define COLOR(k) ((__fixunssfsi((k) * ring->alpha * bright) & 0xFF000000) + 0x467F)

#define RAISE(height) \
    v[0].y = v[1].y = v[8].y = v[9].y += ring->scale * (height); \
    v[4].y = v[5].y += ring->scale * (height); \
    v[2].y = v[3].y = v[6].y = v[7].y += ring->scale * (height)

#define ALL_COLORS(c) \
    v[1].color = v[2].color = v[3].color = v[4].color = v[5].color = v[6].color = v[7].color = v[8].color = v[9].color = v[0].color = (c)

void func_0013CB10(void) {
    Vertex v[10];
    Vertex quad[4];
    Ring *ring;
    f32 pulse;
    f32 bright;
    f32 dx;
    f32 dz;
    f32 x;
    f32 z;
    f32 distance;
    f32 length;
    f32 width;
    f32 rise;
    f32 t;
    f32 r;
    u32 color;
    s32 i;

    Begin();
    SetOrigin(0, D_001703A0->unit->x, 0.1f, D_001703A0->unit->z);
    SetYaw(0, (s32)(Atan2(D_001703A0->ring.position->x - D_001703A0->unit->x, D_001703A0->ring.position->z - D_001703A0->unit->z) * 65536.0 / D_00168DF0));
    pulse = (Cos((D_00161880 & 0x3F) << 10) + 1.0f) * 0.5f;
    ring = &D_001703A0->ring;
    dx = ring->position->x - D_001703A0->unit->x;
    dz = ring->position->z - D_001703A0->unit->z;
    if (__builtin_fabsf(dx) < 0.1f) {
        dx = 0.1f;
    }
    if (__builtin_fabsf(dz) < 0.1f) {
        dz = 0.1f;
    }
    x = (dz * D_001703A0->unit->x / dx - D_001703A0->unit->z) * (dx * dz / (dx * dx + dz * dz));
    z = -dx / dz * x;
    distance = x * x + z * z;
    length = Sqrt(1690000.0f - distance);
    if (Sqrt(dx * dx + dz * dz) < Sqrt((ring->position->x - x) * (ring->position->x - x) + (ring->position->z - z) * (ring->position->z - z))
        && Sqrt((D_001703A0->unit->x - x) * (D_001703A0->unit->x - x) + (D_001703A0->unit->z - z) * (D_001703A0->unit->z - z))
            < Sqrt((ring->position->x - x) * (ring->position->x - x) + (ring->position->z - z) * (ring->position->z - z))) {
        length -= Sqrt(D_001703A0->unit->x * D_001703A0->unit->x + D_001703A0->unit->z * D_001703A0->unit->z - distance);
    } else {
        length += Sqrt(D_001703A0->unit->x * D_001703A0->unit->x + D_001703A0->unit->z * D_001703A0->unit->z - (x * x + z * z));
    }
    SetState(0, 8);
    SetState(1, 10);
    SetDepth(1);
    bright = pulse * 0.5f + 0.5f;
    v[0].y = v[1].y = v[8].y = v[9].y = 8.0f;
    v[4].y = v[5].y = 0.0f;
    v[2].y = v[3].y = v[6].y = v[7].y = 4.0f;
    for (i = 0; i < 5;) {
        color = COLOR((5 - i) * 0.2f * 4278190080.0f);
        ALL_COLORS(color);
        v[0].x = v[2].x = v[4].x = v[6].x = v[8].x = (f32)ring->radius * ring->scale;
        v[1].x = v[3].x = v[5].x = v[7].x = v[9].x = -((f32)ring->radius * ring->scale);
        v[2].z = v[3].z = -4.0f;
        v[6].z = v[7].z = 4.0f;
        v[0].z = v[1].z = v[4].z = v[5].z = v[8].z = v[9].z = 0.0f;
        Draw(v, 10);
        v[1].color = v[3].color = v[5].color = v[7].color = v[9].color = 0x467F;
        v[0].x = v[1].x = v[4].x = v[5].x = v[8].x = v[9].x = (f32)ring->radius * ring->scale;
        v[2].x = v[3].x = (f32)ring->radius * ring->scale - 4.0f;
        v[0].z = v[2].z = v[4].z = v[6].z = v[8].z = 0.0f;
        v[6].x = v[7].x = (f32)ring->radius * ring->scale + 4.0f;
        v[1].z = v[3].z = v[5].z = v[7].z = v[9].z = length * ring->scale;
        Draw(v, 10);
        v[0].x = v[1].x = v[4].x = v[5].x = v[8].x = v[9].x = -((f32)ring->radius * ring->scale);
        v[2].x = v[3].x = -((f32)ring->radius * ring->scale) - 4.0f;
        v[6].x = v[7].x = -((f32)ring->radius * ring->scale) + 4.0f;
        Draw(v, 10);
        switch (i) {
        case 0:
            RAISE(40.0f);
            break;
        case 1:
            RAISE(50.0f);
            break;
        case 2:
            RAISE(70.0f);
            break;
        case 3:
            RAISE(140.0f);
            break;
        }
        i++;
    }
    v[0].y = v[8].y = v[6].y = v[4].y = v[2].y = 0.0f;
    v[1].y = v[9].y = v[7].y = v[5].y = v[3].y = 500.0f;
    for (i = 0; i < 2;) {
        t = (f32)((D_00161880 + (i << 6)) & 0x7F) * 0.009765625f - 0.25f;
        if (t < 0.0f) {
            t += 0.25f;
            bright = pulse * 0.5f + 0.5f;
            t *= 4.0f;
            r = (f32)ring->radius * ring->scale * t;
            v[0].color = v[8].color = v[6].color = v[4].color = v[2].color = COLOR(t * 4278190080.0f);
            v[1].color = v[9].color = v[7].color = v[5].color = v[3].color = COLOR(t * 1056964608.0f);
            v[0].x = v[1].x = v[8].x = v[9].x = r - 4.0f;
            v[2].x = v[3].x = v[6].x = v[7].x = r;
            v[4].x = v[5].x = r + 4.0f;
            v[0].z = v[1].z = v[4].z = v[5].z = v[8].z = v[9].z = 0.0f;
            v[2].z = v[3].z = 4.0f;
            v[6].z = v[7].z = -4.0f;
        } else {
            rise = (1.0f - Sin((s32)(t * 16384.0f))) * length;
            t = 1.0f - t;
            bright = pulse * 0.5f + 0.5f;
            v[0].color = v[8].color = v[6].color = v[4].color = v[2].color = COLOR(t * 4278190080.0f);
            v[1].color = v[9].color = v[7].color = v[5].color = v[3].color = COLOR(t * 1056964608.0f);
            v[0].x = v[1].x = v[8].x = v[9].x = (f32)ring->radius * ring->scale - 4.0f;
            v[2].x = v[3].x = v[6].x = v[7].x = (f32)ring->radius * ring->scale;
            v[4].x = v[5].x = (f32)ring->radius * ring->scale + 4.0f;
            v[0].z = v[1].z = v[4].z = v[5].z = v[8].z = v[9].z = rise;
            v[2].z = v[3].z = rise + 4.0f;
            v[6].z = v[7].z = rise - 4.0f;
        }
        Draw(v, 10);
        i++;
        v[0].x = v[1].x = v[8].x = v[9].x = -v[9].x;
        v[2].x = v[3].x = v[6].x = v[7].x = -v[7].x;
        v[4].x = v[5].x = -v[5].x;
        Draw(v, 10);
    }
    EndBlend();
    SetState(0, 8);
    SetState(1, 6);
    SetDepth(1);
    quad[0].x = quad[2].x = (f32)ring->radius * ring->scale;
    quad[0].z = quad[1].z = 0.0f;
    quad[1].x = quad[3].x = (f32)-ring->radius * ring->scale;
    quad[0].y = quad[1].y = quad[2].y = quad[3].y = 0.0f;
    quad[2].z = quad[3].z = length * ring->scale;
    color = (((__fixunssfsi(ring->alpha * 2684354560.0f) & 0xFF000000) | (__fixunssfsi(pulse * 8388608.0f) & 0xFF0000)) | 0x80E0)
        + ((__fixunssfsi(pulse * 16.0f) & 0xFF) + (__fixunssfsi(pulse * 16384.0f) & 0xFF00));
    quad[0].color = quad[1].color = color;
    quad[2].color = quad[3].color = 0x40E0;
    Draw(quad, 4);
    EndBlend();
    End();
}
