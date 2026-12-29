/* Parked: score 25. 480 and 380 are in each other's float register in the first quad of state 2. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    s32 state;
    s32 frame;
    f32 dx;
    f32 dy;
} Shatter001162A8;
typedef union { s32 all; struct { s16 u, v; } s; } Uv001162A8;
typedef struct  {
    s32 position;
    s32 color;
    s32 uv;
} Quad001162A8;
extern Shatter001162A8 D_16CBF0;
extern u8 D_0016CBE8[];
extern void func_0010B0B0(Quad001162A8 *, s32);
extern void func_0010DEB8(Quad001162A8 *, f32, s32, u32);
extern void func_0010B130(Quad001162A8 *);

void func_001162A8(void) {
    Quad001162A8 quad;
    Quad001162A8 wide;
    f32 *v;
    Shatter001162A8 *state = &D_16CBF0;
    f32 *p;
    s32 i;
    (*((void (**)(void *)) njSetTextureSlot))(D_0016CBE8);
        njSetTextureNum(0);

    switch (state->state) {
        case 0:
            njRenderTextureNum(0);
            state->frame = 0;
            state->dx = 0.0f;
            state->dy = 0.0f;
            state->state++;
        case 1:
            func_0010B0B0(&quad, 4);
            p = (f32 *) quad.position;
            p[0] = 0.0f;
            p[1] = 0.0f;
            p[2] = 640.0f;
            p[3] = 0.0f;
            p[4] = 0.0f;
            p[5] = 480.0f;
            p[6] = 640.0f;
            p[7] = 480.0f;
            ((Uv001162A8 *) quad.uv)[0].s.u = 0;
            ((Uv001162A8 *) quad.uv)[0].s.v = 0;
            ((Uv001162A8 *) quad.uv)[1].s.u = 160;
            ((Uv001162A8 *) quad.uv)[1].s.v = 0;
            ((Uv001162A8 *) quad.uv)[2].s.u = 0;
            ((Uv001162A8 *) quad.uv)[2].s.v = 240;
            ((Uv001162A8 *) quad.uv)[3].s.u = 160;
            ((Uv001162A8 *) quad.uv)[3].s.v = 240;
            for (i = 0; i < 4; i++) {
            ((u32 *) quad.color)[i] = 0xFFFFFFFF;
        }
            func_0010DEB8(&quad, -3.0f, 2, 0x80000022);
            func_0010B130(&quad);
            state->frame = 0;
            state->state++;
            break;
        case 2:
            state->dx += state->frame * 0.0625f;
            state->dy += state->frame * 0.25f;
            (*((void (**)(void *)) njSetTextureSlot))(D_0016CBE8);
            njSetTextureNum(0);
            func_0010B0B0(&wide, 5);
            for (i = 0; i < 5; i++) {
            ((u32 *) wide.color)[i] = ~(state->frame << 26);
        }
            p = (f32 *) wide.position;
            p[0] = 0.0f;
            p[1] = 0.0f;
            p[2] = 0.0f;
            p[3] = 480.0f;
            p[4] = 260.0f;
            p[5] = 0.0f;
            p[6] = 260.0f;
            p[7] = 480.0f;
            p[8] = 380.0f;
            p[9] = 0.0f;
            v = p;
            for (i = 0; i < 5; i++) {
            v[0] -= state->dx;
            v[1] += state->dy;
            v += 2;
        }
            ((Uv001162A8 *) wide.uv)[0].s.u = 0;
            ((Uv001162A8 *) wide.uv)[0].s.v = 0;
            ((Uv001162A8 *) wide.uv)[1].s.u = 0;
            ((Uv001162A8 *) wide.uv)[1].s.v = 240;
            ((Uv001162A8 *) wide.uv)[2].s.u = 65;
            ((Uv001162A8 *) wide.uv)[2].s.v = 0;
            ((Uv001162A8 *) wide.uv)[3].s.u = 65;
            ((Uv001162A8 *) wide.uv)[3].s.v = 240;
            ((Uv001162A8 *) wide.uv)[4].s.u = 95;
            ((Uv001162A8 *) wide.uv)[4].s.v = 0;
            func_0010DEB8(&wide, -3.0f, 3, 0x80000062);
            p = (f32 *) wide.position;
            p[0] = 260.0f;
            p[1] = 480.0f;
            p[2] = 380.0f;
            p[3] = 0.0f;
            p[4] = 380.0f;
            p[5] = 480.0f;
            p[6] = 640.0f;
            p[7] = 0.0f;
            p[8] = 640.0f;
            p[9] = 480.0f;
            v = p;
            for (i = 0; i < 5; i++) {
            v[0] += state->dx;
            v[1] -= state->dy;
            v += 2;
        }
            ((Uv001162A8 *) wide.uv)[0].s.u = 65;
            ((Uv001162A8 *) wide.uv)[0].s.v = 240;
            ((Uv001162A8 *) wide.uv)[1].s.u = 95;
            ((Uv001162A8 *) wide.uv)[1].s.v = 0;
            ((Uv001162A8 *) wide.uv)[2].s.u = 95;
            ((Uv001162A8 *) wide.uv)[2].s.v = 240;
            ((Uv001162A8 *) wide.uv)[3].s.u = 160;
            ((Uv001162A8 *) wide.uv)[3].s.v = 0;
            ((Uv001162A8 *) wide.uv)[4].s.u = 160;
            ((Uv001162A8 *) wide.uv)[4].s.v = 240;
            func_0010DEB8(&wide, -3.0f, 3, 0x80000062);
            func_0010B130(&wide);
            if ((++state->frame) >= 0x40) {
            state->state = 0;
        }
            break;
    }
}
