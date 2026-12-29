#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Vertex;

typedef struct {
    u8 unk0[8];
    s32 radius;
    f32 scale;
    f32 alpha;
} Ring;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 unk0[0x78];
    Ring ring;
} Gate;

typedef struct {
    u8 unk0[0x7C];
    Vec *position;
} GateModel;

extern GateModel *btlTargetMenu;
extern s32 btlFrameCount;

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
    v[9].y += ring->scale * (height);                                                                                  \
    v[3].y += ring->scale * (height);                                                                                  \
    v[7].y += ring->scale * (height);                                                                                  \
    v[0].y = v[1].y = v[4].y = v[5].y = v[8].y = v[9].y;                                                               \
    v[2].y = v[3].y;                                                                                                   \
    v[6].y = v[7].y;                                                                                                   \
    Draw(v, 10)

#define Sin(a) (((f32 (*)(s32)) * (s32 *)njSinSlot)(a))
#define Cos(a) (((f32 (*)(s32)) * (s32 *)njCosSlot)(a))

/* The circle around the target: five bands of light one over the other, four
 * pillars that run round it, and the floor. */
void TargetCircleDraw(void) {
    Vertex v[10];
    Vertex disc[66];
    Ring *ring;
    f32 radius;
    f32 glow;
    f32 x;
    f32 z;
    s32 spin;
    s32 i;

    Begin();
    njTranslate(0, btlTargetMenu->position->x, 0.1f, btlTargetMenu->position->z);
    ring = &((Gate *)btlTargetMenu)->ring;
    radius = (f32)ring->radius * ring->scale;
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
