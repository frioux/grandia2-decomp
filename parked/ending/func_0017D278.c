#include "common.h"
#include "slots.h"

typedef struct  {
    f32 pos[4][2];
    u32 col[4];
    s16 uv[4][2];
} Line17D278;
typedef struct  {
    f32 (*pos)[2];
    u32 *col;
    s16 (*uv)[2];
    s32 count;
} Quad17D278;
extern u32 D_0017FA04;
extern s32 D_0017FC34;
extern u8 D_0017FC40[];
extern u32 D_00182890;
extern u32 D_00182894;
extern u32 D_00182898;
extern Line17D278 D_001828A0[];

void func_0017D278(void) {
    Quad17D278 quad;
    f32 pos[4][2];
    u32 col[4];
    s16 uv[4][2];
    s32 i;
    quad.pos = pos;
    quad.col = col;
    quad.uv = uv;
    quad.count = 4;
    col[0] = (col[1] = (col[2] = (col[3] = D_00182894)));
    if (((s32) D_00182890) >= 2) {
        D_00182894 += 0x02000000;
        if (D_00182894 >= D_00182898) {
            D_00182894 = D_00182898;
        }
    }
    uv[0][0] = 0;
    uv[3][1] = 0xFF;
    uv[0][1] = 0;
    while (0) {
        uv[1][0] = 0xFF;
    }
    uv[1][1] = 0;
    do {
    }
    while (0);
    uv[2][0] = 0xFF;
    uv[2][1] = 0xFF;
    uv[3][0] = 0;
    do {
    }
    while (0);
    pos[0][0] = (pos[0][1] = (pos[1][1] = (pos[3][0] = 0.0f)));
    pos[1][0] = (pos[2][0] = 640.0f);
    pos[2][1] = (pos[3][1] = 480.0f);
    (*((void (**)(Quad17D278 *, s32, u32, f32)) njDrawPolygon2DSlot))(&quad, 4, 0x60, 0.0625f);
    (*((void (**)(u8 *)) njSetTextureSlot))(D_0017FC40);
    for (i = 0; i < 0x18; i++) {
        quad.pos = D_001828A0[i].pos;
        quad.col = D_001828A0[i].col;
        quad.uv = D_001828A0[i].uv;
        quad.count = 4;
        if ((D_0017FA04 < 0xB) || ((i != ((((s32) D_00182890) % 24) - 1)) && (i != ((((s32) D_00182890) % 24) - 2)))) {
            if (D_0017FC34 == 1) {
                D_001828A0[i].pos[0][1] = (D_001828A0[i].pos[1][1] = D_001828A0[i].pos[0][1] - 1.2f);
            } else {
                D_001828A0[i].pos[0][1] = (D_001828A0[i].pos[1][1] = D_001828A0[i].pos[0][1] - 1.0f);
            }
            do {
                D_001828A0[i].pos[2][1] = (D_001828A0[i].pos[3][1] = D_001828A0[i].pos[0][1] + 32.0f);
            }
            while (0);
        }
        if ((D_001828A0[i].pos[0][1] < 96.0f) && (D_001828A0[i].pos[0][1] > 64.0f)) {
            if (D_001828A0[i].col[0] & 0xFF000000) {
                D_001828A0[i].col[1] = (D_001828A0[i].col[0] += 0xF8000000);
            }
        } else
            if ((D_001828A0[i].pos[0][1] < 420.0f) && (D_001828A0[i].pos[0][1] > 388.0f)) {
            if ((D_001828A0[i].col[0] & 0xFF000000) != 0xFF000000) {
                D_001828A0[i].col[1] = (D_001828A0[i].col[0] += 0x08000000);
            }
        }
        if ((D_001828A0[i].pos[2][1] < 96.0f) && (D_001828A0[i].pos[2][1] > 64.0f)) {
            if (D_001828A0[i].col[2] & 0xFF000000) {
                D_001828A0[i].col[3] = (D_001828A0[i].col[2] += 0xF8000000);
            }
        } else
            if ((D_001828A0[i].pos[2][1] < 420.0f) && (D_001828A0[i].pos[2][1] > 388.0f)) {
            if ((D_001828A0[i].col[2] & 0xFF000000) != 0xFF000000) {
                D_001828A0[i].col[3] = (D_001828A0[i].col[2] += 0x08000000);
            }
        }
        (*((void (**)(s32)) njSetTextureNumSlot))(i);
        (*((void (**)(Quad17D278 *, s32, u32, f32)) njDrawPolygon2DSlot))(&quad, 4, 0x80000060, 0.06666667f);
    }
}
