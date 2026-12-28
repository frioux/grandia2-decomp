/* Parked: score 2160. The quad stores reload their pointers in another order. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    s32 state;
    s32 frame;
    f32 dx;
    f32 dy;
} Shatter001162A8;
typedef struct  {
    s32 u : 16;
    s32 v : 16;
} Uv001162A8;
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
    f32 *p;
    s32 i;
    (*((void (**)(void *)) njSetTextureSlot))(D_0016CBE8);
    (*((void (**)(s32)) njSetTextureNumSlot))(0);
    switch (D_16CBF0.state) {
        case 0:
            njRenderTextureNum(0);
            D_16CBF0.frame = 0;
            D_16CBF0.dx = 0.0f;
            D_16CBF0.dy = 0.0f;
            D_16CBF0.state++;
        case 1:
            func_0010B0B0(&quad, 4);
            p = (f32 *) quad.position;
            p[0] = 0.0f;
            p[1] = 0.0f;
            p[2] = 640.0f;
            p[0x4] = 0.0f;
            p[4] = 0.0f;
            p[5] = 480.0f;
            p[6] = 640.0f;
            p[7] = 480.0f;
            do {
        }
        while (0);
            ((Uv001162A8 *) quad.uv)[0].u = 0;
            ((Uv001162A8 *) quad.uv)[0].v = 0;
            ((Uv001162A8 *) quad.uv)[1].u = 160;
            ((Uv001162A8 *) quad.uv)[1].v = 0;
            ((Uv001162A8 *) quad.uv)[2].u = 0;
            ((Uv001162A8 *) quad.uv)[2].v = 240;
            ((Uv001162A8 *) quad.uv)[0x4].u = 160;
            do {
        }
        while (0);
            ((Uv001162A8 *) quad.uv)[0x4].v = 240;
            for (i = 0; i < 4; i++) {
            ((u32 *) quad.color)[i] = 0xFFFFFFFF;
        }
            func_0010DEB8(&quad, -3.0f, 2, 0x80000022);
            func_0010B130(&quad);
            D_16CBF0.frame = 0;
            D_16CBF0.state++;
            break;
        case 2:
            D_16CBF0.dy += D_16CBF0.frame * 0.25f;
            D_16CBF0.dx += D_16CBF0.frame * 0.0625f;
            (*((void (**)(void *)) njSetTextureSlot))(D_0016CBE8);
            njSetTextureNum(0);
            func_0010B0B0(&quad, 5);
            for (i = 0; i < 5; i++) {
            ((u32 *) quad.color)[i] = ~(D_16CBF0.frame << 26);
        }
            p = (f32 *) quad.position;
            p[0] = 0.0f;
            p[1] = 0.0f;
            p[2] = 0.0f;
            p[0x4] = 480.0f;
            p[4] = 260.0f;
            p[5] = 0.0f;
            p[6] = 260.0f;
            p[7] = 480.0f;
            p[8] = 380.0f;
            p[9] = 0.0f;
            for (i = 0; i < 5; i++) {
            p[0] -= D_16CBF0.dx;
            p[1] += D_16CBF0.dy;
            p += 2;
        }
            ((Uv001162A8 *) quad.uv)[0].u = 0;
            ((Uv001162A8 *) quad.uv)[0].v = 0;
            ((Uv001162A8 *) quad.uv)[1].u = 0;
            ((Uv001162A8 *) quad.uv)[1].v = 240;
            ((Uv001162A8 *) quad.uv)[2].u = 65;
            ((Uv001162A8 *) quad.uv)[2].v = 0;
            ((Uv001162A8 *) quad.uv)[0x4].u = 65;
            ((Uv001162A8 *) quad.uv)[0x4].v = 240;
            ((Uv001162A8 *) quad.uv)[4].u = 95;
            ((Uv001162A8 *) quad.uv)[4].v = 0;
            func_0010DEB8(&quad, -3.0f, 0x4, 0x80000062);
            p = (f32 *) quad.position;
            p[0] = 260.0f;
            p[1] = 480.0f;
            p[2] = 380.0f;
            p[0x4] = 0.0f;
            p[4] = 380.0f;
            p[5] = 480.0f;
            p[6] = 640.0f;
            p[7] = 0.0f;
            p[8] = 640.0f;
            p[9] = 480.0f;
            for (i = 0; i < 5; i++) {
            p[0] += D_16CBF0.dx;
            p[1] -= D_16CBF0.dy;
            p += 2;
        }
            ((Uv001162A8 *) quad.uv)[0].u = 65;
            ((Uv001162A8 *) quad.uv)[0].v = 240;
            ((Uv001162A8 *) quad.uv)[1].u = 95;
            ((Uv001162A8 *) quad.uv)[1].v = 0;
            ((Uv001162A8 *) quad.uv)[2].u = 95;
            ((Uv001162A8 *) quad.uv)[2].v = 240;
            ((Uv001162A8 *) quad.uv)[0x4].u = 160;
            ((Uv001162A8 *) quad.uv)[0x4].v = 0;
            ((Uv001162A8 *) quad.uv)[4].u = 160;
            ((Uv001162A8 *) quad.uv)[4].v = 240;
            func_0010DEB8(&quad, -3.0f, 0x4, 0x80000062);
            func_0010B130(&quad);
            if ((++D_16CBF0.frame) >= 0x40) {
            D_16CBF0.state = 0;
        }
            break;
    }
}
