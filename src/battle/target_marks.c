/* The circle and the lane drawn on the ground around the target, and the camera for a chosen place. */
#include "common.h"
#include "btl_cmd_menu.h"
#include "slots.h"
#include "btl_actor.h"

#define Begin (*(void (**)(void))njPushMatrixExSlot)
#define SetDepth (*(void (**)(s32))njDrawPolygon3DExStartSlot)
#define Draw ((void (*)(Vertex *, s32)) * (s32 *)njDrawPolygon3DExSetDataSlot)
#define EndBlend (*(void (**)(void))njDrawPolygon3DExEndSlot)
#define COLOR(k) (((u32)(ring->alpha * (k) * (glow * 0.5f + 0.5f)) & 0xFF000000) + 0x7F0900)
#define ALL_COLORS(c)                                                                                                  \
    v[0].color = v[1].color = v[2].color = v[3].color = v[4].color = v[5].color = v[6].color = v[7].color =            \
        v[8].color = v[9].color = (c)
#define RING(k, height)                                                                                                \
    ALL_COLORS(COLOR(k));                                                                                              \
    v[9].y += ring->zoom * (height);                                                                                  \
    v[3].y += ring->zoom * (height);                                                                                  \
    v[7].y += ring->zoom * (height);                                                                                  \
    v[0].y = v[1].y = v[4].y = v[5].y = v[8].y = v[9].y;                                                               \
    v[2].y = v[3].y;                                                                                                   \
    v[6].y = v[7].y;                                                                                                   \
    Draw(v, 10)
#define Sin(a) (((f32 (*)(s32)) * (s32 *)njSinSlot)(a))
#define Cos(a) (((f32 (*)(s32)) * (s32 *)njCosSlot)(a))
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Vertex;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 unk0[0x80];
    Vec position;
} Unit;

typedef struct {
    s32 kind;
    s32 timer;
    s32 step;
    Unit *unit;
} CameraShot;

typedef struct {
    u8 unk0[0x34];
    Vec target;
    u8 unk40[0x14];
    s32 roll;
    f32 distance;
} View;

extern s32 btlFrameCount;

/* The circle around the target: five bands of light one over the other, four
 * pillars that run round it, and the floor. */
void TargetCircleDraw(void) {
    Vertex v[10];
    Vertex disc[66];
    TargetRing *ring;
    f32 radius;
    f32 glow;
    f32 x;
    f32 z;
    s32 spin;
    s32 i;

    Begin();
    njTranslate(0, btlTargetMenu->ring.focus[0], 0.1f, btlTargetMenu->ring.focus[2]);
    ring = &btlTargetMenu->ring;
    radius = (f32)ring->radius * ring->zoom;
    glow = (njSin((btlFrameCount & 0x3F) << 10) + 1.0f) * 0.5f;
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    SetDepth(1);
    v[1].x = v[3].x = v[5].x = v[7].x = v[9].x = 0.0f;
    v[1].z = v[9].z = radius - 4.0f;
    v[5].z = radius + 4.0f;
    v[3].z = v[7].z = radius;
    for (i = 0; i < 33; i++) {
        s32 angle;
        f32 s;
        f32 c;

        angle = i << 11;
        v[0].x = v[1].x;
        v[0].z = v[1].z;
        v[2].x = v[3].x;
        v[2].z = v[3].z;
        v[4].x = v[5].x;
        v[4].z = v[5].z;
        v[6].x = v[7].x;
        v[6].z = v[7].z;
        v[8].x = v[9].x;
        v[8].z = v[9].z;
        s = njSin(angle);
        v[1].x = v[9].x = s * (radius - 4.0f);
        v[3].x = v[7].x = s * radius;
        v[5].x = s * (radius + 4.0f);
        c = njCos(angle);
        v[1].z = v[9].z = c * (radius - 4.0f);
        v[3].z = v[7].z = c * radius;
        v[5].z = c * (radius + 4.0f);
        ALL_COLORS(COLOR(4278190080.0f));
        v[0].y = v[1].y = v[4].y = v[5].y = v[8].y = v[9].y = 4.0f;
        v[2].y = v[3].y = 8.0f;
        v[6].y = v[7].y = 0.0f;
        Draw(v, 10);
        RING(3472883712.0f, 40.0f);
        RING(2667577344.0f, 50.0f);
        RING(1862270976.0f, 70.0f);
        RING(1056964608.0f, 140.0f);
    }
    spin = (u16)(s32)((f32)(btlFrameCount * 1040) / ((f32)ring->radius * 0.01f));
    v[0].color = v[2].color = v[4].color = v[6].color = v[8].color = COLOR(4278190080.0f);
    v[1].color = v[3].color = v[5].color = v[7].color = v[9].color = COLOR(1056964608.0f);
    v[0].y = v[2].y = v[4].y = v[6].y = v[8].y = 0.0f;
    v[1].y = v[3].y = v[5].y = v[7].y = v[9].y = 500.0f;
    for (i = 0; i < 4; i++) {
        if (i < 2) {
            x = njSin(spin) * radius;
            z = njCos(spin) * radius;
        } else {
            x = njSin(-spin) * radius;
            z = njCos(-spin) * radius;
        }
        spin += 0x8000;
        v[0].x = v[1].x = v[8].x = v[9].x = x - 4.0f;
        v[2].x = v[3].x = v[6].x = v[7].x = x;
        v[4].x = v[5].x = x + 4.0f;
        v[0].z = v[1].z = v[4].z = v[5].z = v[8].z = v[9].z = z;
        v[2].z = v[3].z = z + 4.0f;
        v[6].z = v[7].z = z - 4.0f;
        Draw(v, 10);
    }
    EndBlend();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    SetDepth(1);
    for (i = 0; i < 33; i++) {
        s32 angle;

        angle = i << 11;
        disc[i * 2].color = ((u32)(ring->alpha * 2684354560.0f) & 0xFF000000) | ((u32)(glow * 1048576.0f) & 0xFF0000);
        disc[i * 2].color += 0xE04000;
        disc[i * 2].color += (u8)(u32)(glow * 160.0f) + ((u32)(glow * 32768.0f) & 0xFF00);
        disc[i * 2 + 1].color = 0xE00000;
        disc[i * 2].x = Sin(angle) * radius;
        disc[i * 2 + 1].x = Sin(angle) * radius * 0.3f;
        disc[i * 2].z = Cos(angle) * radius;
        disc[i * 2 + 1].z = Cos(angle) * radius * 0.3f;
        disc[i * 2].y = disc[i * 2 + 1].y = 0.0f;
    }
    Draw(disc, 66);
    EndBlend();
    njPopMatrixEx();
}

#define SetYaw (*(void (**)(s32, s32))njRotateYSlot)
#define LANE_COLOR(k) (((u32)((k) * ring->alpha * (pulse * 0.5f + 0.5f)) & 0xFF000000) + 0x467F)
#define RAISE(height)                                                                                                  \
    v[9].y += ring->zoom * (height);                                                                                  \
    v[5].y += ring->zoom * (height);                                                                                  \
    v[7].y += ring->zoom * (height)

/* The lane from the acting unit to its target: five bands of light one over
 * the other, two waves that run along the edges, and the floor. */
void TargetLaneDraw(void) {
    Vertex v[10];
    Vertex quad[4];
    TargetRing *ring;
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
    njTranslate(0, btlTargetMenu->actor->position.x, 0.1f, btlTargetMenu->actor->position.z);
    SetYaw(0, (s32)(atan2f(btlTargetMenu->ring.focus[0] - btlTargetMenu->actor->position.x,
                        btlTargetMenu->ring.focus[2] - btlTargetMenu->actor->position.z) *
                    65536.0 / 6.283184));
    ring = &btlTargetMenu->ring;
    pulse = (njSin((btlFrameCount & 0x3F) << 10) + 1.0f) * 0.5f;
    dx = ring->focus[0] - btlTargetMenu->actor->position.x;
    dz = ring->focus[2] - btlTargetMenu->actor->position.z;
    if (__builtin_fabsf(dx) < 0.1f) {
        dx = 0.1f;
    }
    if (__builtin_fabsf(dz) < 0.1f) {
        dz = 0.1f;
    }
    x = (dz * btlTargetMenu->actor->position.x / dx - btlTargetMenu->actor->position.z) * (dx * dz / (dx * dx + dz * dz));
    z = -dx / dz * x;
    distance = x * x + z * z;
    length = njSqrt(1690000.0f - distance);
    if (njSqrt(dx * dx + dz * dz) < njSqrt((ring->focus[0] - x) * (ring->focus[0] - x) +
                                           (ring->focus[2] - z) * (ring->focus[2] - z)) &&
        njSqrt((btlTargetMenu->actor->position.x - x) * (btlTargetMenu->actor->position.x - x) +
               (btlTargetMenu->actor->position.z - z) * (btlTargetMenu->actor->position.z - z)) <
            njSqrt((ring->focus[0] - x) * (ring->focus[0] - x) +
                   (ring->focus[2] - z) * (ring->focus[2] - z))) {
        length -= njSqrt(btlTargetMenu->actor->position.x * btlTargetMenu->actor->position.x +
                         btlTargetMenu->actor->position.z * btlTargetMenu->actor->position.z - distance);
    } else {
        length += njSqrt(btlTargetMenu->actor->position.x * btlTargetMenu->actor->position.x +
                         btlTargetMenu->actor->position.z * btlTargetMenu->actor->position.z - (x * x + z * z));
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    SetDepth(1);
    v[0].y = v[1].y = v[8].y = v[9].y = 8.0f;
    v[4].y = v[5].y = 0.0f;
    v[2].y = v[3].y = v[6].y = v[7].y = 4.0f;
    for (i = 0; i < 5; i++) {
        u32 color;

        color = LANE_COLOR((5 - i) * 0.2f * 4278190080.0f);
        ALL_COLORS(color);
        v[0].x = v[2].x = v[4].x = v[6].x = v[8].x = (f32)ring->radius * ring->zoom;
        v[1].x = v[3].x = v[5].x = v[7].x = v[9].x = -((f32)ring->radius * ring->zoom);
        v[0].z = v[1].z = v[4].z = v[5].z = v[8].z = v[9].z = 0.0f;
        v[2].z = v[3].z = -4.0f;
        v[6].z = v[7].z = 4.0f;
        Draw(v, 10);
        v[1].color = v[3].color = v[5].color = v[7].color = v[9].color = 0x467F;
        v[0].x = v[1].x = v[4].x = v[5].x = v[8].x = v[9].x = (f32)ring->radius * ring->zoom;
        v[2].x = v[3].x = (f32)ring->radius * ring->zoom - 4.0f;
        v[6].x = v[7].x = (f32)ring->radius * ring->zoom + 4.0f;
        v[0].z = v[2].z = v[4].z = v[6].z = v[8].z = 0.0f;
        v[1].z = v[3].z = v[5].z = v[7].z = v[9].z = length * ring->zoom;
        Draw(v, 10);
        v[0].x = v[1].x = v[4].x = v[5].x = v[8].x = v[9].x = -((f32)ring->radius * ring->zoom);
        v[2].x = v[3].x = -((f32)ring->radius * ring->zoom) - 4.0f;
        v[6].x = v[7].x = -((f32)ring->radius * ring->zoom) + 4.0f;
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
            r = (f32)ring->radius * ring->zoom * part;
            v[0].color = v[2].color = v[4].color = v[6].color = v[8].color = LANE_COLOR(part * 4278190080.0f);
            v[1].color = v[3].color = v[5].color = v[7].color = v[9].color = LANE_COLOR(part * 1056964608.0f);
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
            v[0].color = v[2].color = v[4].color = v[6].color = v[8].color = LANE_COLOR(rest * 4278190080.0f);
            v[1].color = v[3].color = v[5].color = v[7].color = v[9].color = LANE_COLOR(rest * 1056964608.0f);
            v[0].x = v[1].x = v[8].x = v[9].x = (f32)ring->radius * ring->zoom - 4.0f;
            v[2].x = v[3].x = v[6].x = v[7].x = (f32)ring->radius * ring->zoom;
            v[4].x = v[5].x = (f32)ring->radius * ring->zoom + 4.0f;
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
    quad[0].x = quad[2].x = (f32)ring->radius * ring->zoom;
    quad[1].x = quad[3].x = (f32)-ring->radius * ring->zoom;
    quad[0].z = quad[1].z = 0.0f;
    quad[2].z = quad[3].z = length * ring->zoom;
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

void BtlCmdMenuPointCamCb(View *view, CameraShot *shot) {
    Unit *unit;
    Vec *at;
    CmdSpot *spot;
    f32 dx;
    f32 dz;
    f32 distance;
    f32 k;
    f32 total;

    if (shot->step == 0) {
        unit = shot->unit;
        spot = &btlTargetMenu->spots[btlTargetMenu->spot];
        at = &unit->position;
        dx = unit->position.x - spot->x;
        dz = at->z - spot->z;
        distance = njSqrt(dx * dx + dz * dz);
        k = distance / 320.0f;
        view->roll = 0;
        view->distance = distance * 0.5f + 640.0f;
        shot->step++;
        view->target.x = (spot->x * k + unit->position.x) / (k + 1.0f);
        view->target.z = (spot->z * k + at->z) / (k + 1.0f);
        view->target.y = 100.0f;
    }
}
