/* Parked: score 12284, 36 bytes longer. Draws the gate (rings, beams, disc); real C, registers and store order differ. */
#include "common.h"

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

extern GateModel *D_001703A0;
extern s32 D_00161880;
extern u32 __fixunssfsi(f32);

#define Begin (*(void (**)(void))0x10087C)
#define SetOrigin (*(void (**)(s32, f32, f32, f32))0x100A74)
#define Cos (*(f32 (**)(s32))0x100A44)
#define Sin (*(f32 (**)(s32))0x100598)
#define SetState (*(void (**)(s32, s32))0x100588)
#define SetDepth (*(void (**)(s32))0x1005FC)
#define Draw (*(void (**)(Vertex *, s32))0x1005F8)
#define EndBlend (*(void (**)(void))0x1005F4)
#define End (*(void (**)(void))0x10080C)

#define COLOR(k) ((__fixunssfsi(ring->alpha * (k) * bright) & 0xFF000000) + 0x7F0900)

#define RING(k, height) \
    v[1].color = v[2].color = v[3].color = v[4].color = v[5].color = v[6].color = v[7].color = v[8].color = v[9].color = v[0].color = COLOR(k); \
    v[0].y = v[1].y = v[4].y = v[5].y = v[8].y = v[9].y += ring->scale * (height); \
    v[2].y = v[3].y += ring->scale * (height); \
    v[6].y = v[7].y += ring->scale * (height); \
    Draw(v, 10)

void func_0013C110(void) {
    Vertex v[10];
    Vertex disc[66];
    Ring *ring;
    f32 radius;
    f32 glow;
    f32 bright;
    s32 inner;
    f32 outer;
    f32 x;
    f32 z;
    f32 c;
    s32 spin;
    s32 i;
    s16 angle;

    Begin();
    SetOrigin(0, D_001703A0->position->x, 0.1f, D_001703A0->position->z);
    ring = &((Gate *)D_001703A0)->ring;
    radius = (f32)ring->radius * ring->scale;
    glow = (Cos((D_00161880 & 0x3F) << 10) + 1.0f) * 0.5f;
    SetState(0, 8);
    SetState(1, 10);
    SetDepth(1);
    v[1].z = radius - 4.0f;
    v[5].z = radius + 4.0f;
    v[1].x = v[9].x = 0.0f;
    v[3].x = v[5].x = v[7].x = 0.0f;
    v[9].z = radius - 4.0f;
    v[3].z = v[7].z = radius;
    for (i = 0; i < 33;) {
        angle = i << 11;
        inner = radius - 4.0f;
        outer = radius + 4.0f;
        i++;
        v[0].z = v[1].z;
        v[0].x = v[1].x;
        v[2].x = v[3].x;
        v[2].z = v[3].z;
        v[4].x = v[5].x;
        v[4].z = v[5].z;
        v[6].x = v[7].x;
        v[6].z = v[7].z;
        v[8].x = v[9].x;
        v[8].z = v[9].z;
        c = Cos(angle);
        v[1].x = c * inner;
        v[5].x = c * outer;
        v[3].x = c * radius;
        v[9].x = c * inner;
        v[7].x = c * radius;
        c = Sin(angle);
        v[5].z = c * outer;
        v[1].z = c * inner;
        v[3].z = c * radius;
        v[9].z = c * inner;
        v[7].z = c * radius;
        bright = glow * 0.5f + 0.5f;
        v[1].color = v[2].color = v[3].color = v[4].color = v[5].color = v[6].color = v[7].color = v[8].color = v[9].color = v[0].color = COLOR(4278190080.0f);
        v[0].y = v[1].y = v[4].y = v[5].y = v[8].y = v[9].y = 4.0f;
        v[2].y = v[3].y = 8.0f;
        v[6].y = v[7].y = 0.0f;
        Draw(v, 10);
        RING(3472883712.0f, 40.0f);
        RING(2667577344.0f, 50.0f);
        RING(1862270976.0f, 70.0f);
        RING(1056964608.0f, 140.0f);
    }
    spin = (u16)(s32)((f32)(D_00161880 * 1040) / ((f32)ring->radius * 0.01f));
    v[0].color = v[8].color = v[6].color = v[4].color = v[2].color = COLOR(4278190080.0f);
    v[1].color = v[9].color = v[7].color = v[5].color = v[3].color = COLOR(1056964608.0f);
    v[0].y = v[8].y = v[6].y = v[4].y = v[2].y = 0.0f;
    v[1].y = v[9].y = v[7].y = v[5].y = v[3].y = 500.0f;
    for (i = 0; i < 4; i++) {
        if (i < 2) {
            x = Cos(spin) * radius;
            z = Sin(spin) * radius;
        } else {
            x = Cos(-spin) * radius;
            z = Sin(-spin) * radius;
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
    SetState(0, 8);
    SetState(1, 6);
    SetDepth(1);
    for (i = 0; i < 33;) {
        angle = i << 11;
        i++;
        disc[i * 2 - 2].color = ((__fixunssfsi(ring->alpha * 2684354560.0f) & 0xFF000000) | (__fixunssfsi(glow * 1048576.0f) & 0xFF0000)) + 0xE04000 + ((__fixunssfsi(glow * 160.0f) & 0xFF) + (__fixunssfsi(glow * 32768.0f) & 0xFF00));
        disc[i * 2 - 1].color = 0xE00000;
        disc[i * 2 - 2].x = Cos(angle) * radius;
        disc[i * 2 - 1].x = Cos(angle) * radius * 0.3f;
        disc[i * 2 - 2].z = Sin(angle) * radius;
        disc[i * 2 - 1].z = Sin(angle) * radius * 0.3f;
        disc[i * 2 - 1].y = 0.0f;
        disc[i * 2 - 2].y = 0.0f;
    }
    Draw(disc, 0x42);
    EndBlend();
    End();
}
