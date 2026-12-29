/* Parked: score 25. 480 and 380 are in each other's float register in the first quad of state 2; no order of its ten
 * stores tried (66,000 at random) and no chain of equal ones changes that. */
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
extern Shatter001162A8 btlScreenFxKind;
extern u8 btlScreenFxTexList[];
extern void BtlKeyListAlloc8(Quad001162A8 *, s32);
extern void BtlDrawTriangle2D(Quad001162A8 *, f32, s32, u32);
extern void BtlKeyListFree8(Quad001162A8 *);

void FrameEffectSlideDraw(void) {
    Quad001162A8 quad;
    Quad001162A8 wide;
    f32 *v;
    Shatter001162A8 *state = &btlScreenFxKind;
    f32 *p;
    s32 i;
    (*((void (**)(void *)) njSetTextureSlot))(btlScreenFxTexList);
        njSetTextureNum(0);

    switch (state->state) {
        case 0:
            njRenderTextureNum(0);
            state->frame = 0;
            state->dx = 0.0f;
            state->dy = 0.0f;
            state->state++;
        case 1:
            BtlKeyListAlloc8(&quad, 4);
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
            BtlDrawTriangle2D(&quad, -3.0f, 2, 0x80000022);
            BtlKeyListFree8(&quad);
            state->frame = 0;
            state->state++;
            break;
        case 2:
            state->dx += state->frame * 0.0625f;
            state->dy += state->frame * 0.25f;
            (*((void (**)(void *)) njSetTextureSlot))(btlScreenFxTexList);
            njSetTextureNum(0);
            BtlKeyListAlloc8(&wide, 5);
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
            BtlDrawTriangle2D(&wide, -3.0f, 3, 0x80000062);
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
            BtlDrawTriangle2D(&wide, -3.0f, 3, 0x80000062);
            BtlKeyListFree8(&wide);
            if ((++state->frame) >= 0x40) {
            state->state = 0;
        }
            break;
    }
}
