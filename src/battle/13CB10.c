#include "common.h"
#include "slots.h"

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

extern Gate *btlTargetMenu;
extern s32 btlFrameCount;

#define Begin (*(void (**)(void))njPushMatrixExSlot)
#define SetYaw (*(void (**)(s32, s32))njRotateYSlot)
#define SetDepth (*(void (**)(s32))njDrawPolygon3DExStartSlot)
#define Draw ((void (*)(Vertex *, s32)) * (s32 *)njDrawPolygon3DExSetDataSlot)
#define EndBlend (*(void (**)(void))njDrawPolygon3DExEndSlot)

#define COLOR(k) (((u32)((k) * ring->alpha * (pulse * 0.5f + 0.5f)) & 0xFF000000) + 0x467F)

#define RAISE(height)                                                                                                  \
    v[9].y += ring->scale * (height);                                                                                  \
    v[5].y += ring->scale * (height);                                                                                  \
    v[7].y += ring->scale * (height)

#define ALL_COLORS(c)                                                                                                  \
    v[0].color = v[1].color = v[2].color = v[3].color = v[4].color = v[5].color = v[6].color = v[7].color =            \
        v[8].color = v[9].color = (c)

/* The lane from the acting unit to its target: five bands of light one over
 * the other, two waves that run along the edges, and the floor. */
void TargetLaneDraw(void) {
    Vertex v[10];
    Vertex quad[4];
    Ring *ring;
    f32 pulse;
    f32 dx;
    f32 dz;
    f32 x;
    f32 z;
    f32 distance;
    f32 length;
    u32 color;
    u32 greenBlue;
    s32 i;

    Begin();
    njTranslate(0, btlTargetMenu->unit->x, 0.1f, btlTargetMenu->unit->z);
    SetYaw(0, (s32)(atan2f(btlTargetMenu->ring.position->x - btlTargetMenu->unit->x,
                        btlTargetMenu->ring.position->z - btlTargetMenu->unit->z) *
                    65536.0 / 6.283184));
    ring = &btlTargetMenu->ring;
    pulse = (njSin((btlFrameCount & 0x3F) << 10) + 1.0f) * 0.5f;
    dx = ring->position->x - btlTargetMenu->unit->x;
    dz = ring->position->z - btlTargetMenu->unit->z;
    if (__builtin_fabsf(dx) < 0.1f) {
        dx = 0.1f;
    }
    if (__builtin_fabsf(dz) < 0.1f) {
        dz = 0.1f;
    }
    x = (dz * btlTargetMenu->unit->x / dx - btlTargetMenu->unit->z) * (dx * dz / (dx * dx + dz * dz));
    z = -dx / dz * x;
    distance = x * x + z * z;
    length = njSqrt(1690000.0f - distance);
    if (njSqrt(dx * dx + dz * dz) < njSqrt((ring->position->x - x) * (ring->position->x - x) +
                                           (ring->position->z - z) * (ring->position->z - z)) &&
        njSqrt((btlTargetMenu->unit->x - x) * (btlTargetMenu->unit->x - x) +
               (btlTargetMenu->unit->z - z) * (btlTargetMenu->unit->z - z)) <
            njSqrt((ring->position->x - x) * (ring->position->x - x) +
                   (ring->position->z - z) * (ring->position->z - z))) {
        length -= njSqrt(btlTargetMenu->unit->x * btlTargetMenu->unit->x +
                         btlTargetMenu->unit->z * btlTargetMenu->unit->z - distance);
    } else {
        length += njSqrt(btlTargetMenu->unit->x * btlTargetMenu->unit->x +
                         btlTargetMenu->unit->z * btlTargetMenu->unit->z - (x * x + z * z));
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    SetDepth(1);
    v[0].y = v[1].y = v[8].y = v[9].y = 8.0f;
    v[4].y = v[5].y = 0.0f;
    v[2].y = v[3].y = v[6].y = v[7].y = 4.0f;
    for (i = 0; i < 5; i++) {
        u32 color;

        color = COLOR((5 - i) * 0.2f * 4278190080.0f);
        ALL_COLORS(color);
        v[0].x = v[2].x = v[4].x = v[6].x = v[8].x = (f32)ring->radius * ring->scale;
        v[1].x = v[3].x = v[5].x = v[7].x = v[9].x = -((f32)ring->radius * ring->scale);
        v[0].z = v[1].z = v[4].z = v[5].z = v[8].z = v[9].z = 0.0f;
        v[2].z = v[3].z = -4.0f;
        v[6].z = v[7].z = 4.0f;
        Draw(v, 10);
        v[1].color = v[3].color = v[5].color = v[7].color = v[9].color = 0x467F;
        v[0].x = v[1].x = v[4].x = v[5].x = v[8].x = v[9].x = (f32)ring->radius * ring->scale;
        v[2].x = v[3].x = (f32)ring->radius * ring->scale - 4.0f;
        v[6].x = v[7].x = (f32)ring->radius * ring->scale + 4.0f;
        v[0].z = v[2].z = v[4].z = v[6].z = v[8].z = 0.0f;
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
        v[0].y = v[1].y = v[8].y = v[9].y;
        v[4].y = v[5].y;
        v[2].y = v[3].y = v[6].y = v[7].y;
    }
    v[0].y = v[2].y = v[4].y = v[6].y = v[8].y = 0.0f;
    v[1].y = v[3].y = v[5].y = v[7].y = v[9].y = 500.0f;
    for (i = 0; i < 2; i++) {
        f32 t;

        t = (f32)((btlFrameCount + (i << 6)) & 0x7F) * 0.009765625f - 0.25f;
        if (t < 0.0f) {
            f32 part;
            f32 r;

            part = (t + 0.25f) * 4.0f;
            r = (f32)ring->radius * ring->scale * part;
            v[0].color = v[2].color = v[4].color = v[6].color = v[8].color = COLOR(part * 4278190080.0f);
            v[1].color = v[3].color = v[5].color = v[7].color = v[9].color = COLOR(part * 1056964608.0f);
            v[0].x = v[1].x = v[8].x = v[9].x = r - 4.0f;
            v[2].x = v[3].x = v[6].x = v[7].x = r;
            v[4].x = v[5].x = r + 4.0f;
            v[0].z = v[1].z = v[4].z = v[5].z = v[8].z = v[9].z = 0.0f;
            v[2].z = v[3].z = 4.0f;
            v[6].z = v[7].z = -4.0f;
        } else {
            f32 rest;
            f32 rise;

            rise = length * (1.0f - njCos((s32)(t * 16384.0f)));
            rest = 1.0f - t;
            v[0].color = v[2].color = v[4].color = v[6].color = v[8].color = COLOR(rest * 4278190080.0f);
            v[1].color = v[3].color = v[5].color = v[7].color = v[9].color = COLOR(rest * 1056964608.0f);
            v[0].x = v[1].x = v[8].x = v[9].x = (f32)ring->radius * ring->scale - 4.0f;
            v[2].x = v[3].x = v[6].x = v[7].x = (f32)ring->radius * ring->scale;
            v[4].x = v[5].x = (f32)ring->radius * ring->scale + 4.0f;
            v[0].z = v[1].z = v[4].z = v[5].z = v[8].z = v[9].z = rise;
            v[2].z = v[3].z = rise + 4.0f;
            v[6].z = v[7].z = rise - 4.0f;
        }
        Draw(v, 10);
        v[0].x = v[1].x = v[8].x = v[9].x = -v[9].x;
        v[2].x = v[3].x = v[6].x = v[7].x = -v[7].x;
        v[4].x = v[5].x = -v[5].x;
        Draw(v, 10);
    }
    EndBlend();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    SetDepth(1);
    quad[0].x = quad[2].x = (f32)ring->radius * ring->scale;
    quad[1].x = quad[3].x = (f32)-ring->radius * ring->scale;
    quad[0].z = quad[1].z = 0.0f;
    quad[2].z = quad[3].z = length * ring->scale;
    quad[0].y = quad[1].y = quad[2].y = quad[3].y = 0.0f;
    color = (u32)(ring->alpha * 2684354560.0f) & 0xFF000000;
    color |= (u32)(pulse * 8388608.0f) & 0xFF0000;
    color |= 0x80E0;
    greenBlue = (u32)(pulse * 16.0f) & 0xFF;
    greenBlue += (u32)(pulse * 16384.0f) & 0xFF00;
    color += greenBlue;
    quad[0].color = quad[1].color = color;
    quad[2].color = quad[3].color = 0x40E0;
    Draw(quad, 4);
    EndBlend();
    njPopMatrixEx();
}
