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
extern u8 endingTextTexList[];
extern u32 gEndingLineNumber;
extern u32 D_00182894;
extern u32 D_00182898;
extern Line17D278 gEndingLineQuads[];

void EndingDrawLines(void) {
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
    if (((s32) gEndingLineNumber) >= 2) {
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
    (*((void (**)(u8 *)) njSetTextureSlot))(endingTextTexList);
    for (i = 0; i < 0x18; i++) {
        quad.pos = gEndingLineQuads[i].pos;
        quad.col = gEndingLineQuads[i].col;
        quad.uv = gEndingLineQuads[i].uv;
        quad.count = 4;
        if ((D_0017FA04 < 0xB) || ((i != ((((s32) gEndingLineNumber) % 24) - 1)) && (i != ((((s32) gEndingLineNumber) % 24) - 2)))) {
            if (D_0017FC34 == 1) {
                gEndingLineQuads[i].pos[0][1] = (gEndingLineQuads[i].pos[1][1] = gEndingLineQuads[i].pos[0][1] - 1.2f);
            } else {
                gEndingLineQuads[i].pos[0][1] = (gEndingLineQuads[i].pos[1][1] = gEndingLineQuads[i].pos[0][1] - 1.0f);
            }
            do {
                gEndingLineQuads[i].pos[2][1] = (gEndingLineQuads[i].pos[3][1] = gEndingLineQuads[i].pos[0][1] + 32.0f);
            }
            while (0);
        }
        if ((gEndingLineQuads[i].pos[0][1] < 96.0f) && (gEndingLineQuads[i].pos[0][1] > 64.0f)) {
            if (gEndingLineQuads[i].col[0] & 0xFF000000) {
                gEndingLineQuads[i].col[1] = (gEndingLineQuads[i].col[0] += 0xF8000000);
            }
        } else
            if ((gEndingLineQuads[i].pos[0][1] < 420.0f) && (gEndingLineQuads[i].pos[0][1] > 388.0f)) {
            if ((gEndingLineQuads[i].col[0] & 0xFF000000) != 0xFF000000) {
                gEndingLineQuads[i].col[1] = (gEndingLineQuads[i].col[0] += 0x08000000);
            }
        }
        if ((gEndingLineQuads[i].pos[2][1] < 96.0f) && (gEndingLineQuads[i].pos[2][1] > 64.0f)) {
            if (gEndingLineQuads[i].col[2] & 0xFF000000) {
                gEndingLineQuads[i].col[3] = (gEndingLineQuads[i].col[2] += 0xF8000000);
            }
        } else
            if ((gEndingLineQuads[i].pos[2][1] < 420.0f) && (gEndingLineQuads[i].pos[2][1] > 388.0f)) {
            if ((gEndingLineQuads[i].col[2] & 0xFF000000) != 0xFF000000) {
                gEndingLineQuads[i].col[3] = (gEndingLineQuads[i].col[2] += 0x08000000);
            }
        }
        (*((void (**)(s32)) njSetTextureNumSlot))(i);
        (*((void (**)(Quad17D278 *, s32, u32, f32)) njDrawPolygon2DSlot))(&quad, 4, 0x80000060, 0.06666667f);
    }
}
