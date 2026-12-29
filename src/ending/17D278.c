#include "common.h"
#include "ninja.h"
#include "field_draw.h"
#include "slots.h"

typedef struct  {
    NJS_POINT2 pos[4];
    NJS_COLOR col[4];
    NJS_COLOR uv[4];
} Line17D278;

typedef struct  {
    NJS_POINT2 *pos;
    NJS_COLOR *col;
    NJS_COLOR *uv;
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
    NJS_POINT2 pos[4];
    NJS_COLOR col[4];
    NJS_COLOR uv[4];
    s32 i;
    quad.pos = pos;
    quad.col = col;
    quad.uv = uv;
    quad.count = 4;
    col[0].color = (col[1].color = (col[2].color = (col[3].color = D_00182894)));
    if (((s32) D_00182890) >= 2) {
        D_00182894 += 0x02000000;
        if (D_00182894 >= D_00182898) {
            D_00182894 = D_00182898;
        }
    }
    uv[0].tex.u = 0; uv[0].tex.v = 0;
    uv[1].tex.u = 0xFF; uv[1].tex.v = 0;
    uv[2].tex.u = 0xFF; uv[2].tex.v = 0xFF;
    uv[3].tex.u = 0; uv[3].tex.v = 0xFF;
    pos[0].x = pos[3].x = 0.0f;
    pos[1].x = pos[2].x = 640.0f;
    pos[0].y = pos[1].y = 0.0f;
    pos[2].y = pos[3].y = 480.0f;
    (*((void (**)(Quad17D278 *, s32, u32, f32)) njDrawPolygon2DSlot))(&quad, 4, 0x60, 0.0625f);
    (*((void (**)(u8 *)) njSetTextureSlot))(D_0017FC40);
    for (i = 0; i < 0x18; i++) {
        quad.pos = D_001828A0[i].pos;
        quad.col = D_001828A0[i].col;
        quad.uv = D_001828A0[i].uv;
        quad.count = 4;
        if ((D_0017FA04 < 0xB) || ((i != ((((s32) D_00182890) % 24) - 1)) && (i != ((((s32) D_00182890) % 24) - 2)))) {
            if (D_0017FC34 == 1) {
                D_001828A0[i].pos[0].y = (D_001828A0[i].pos[1].y = D_001828A0[i].pos[0].y - 1.2f);
            } else {
                D_001828A0[i].pos[0].y = (D_001828A0[i].pos[1].y = D_001828A0[i].pos[0].y - 1.0f);
            }
                D_001828A0[i].pos[2].y = (D_001828A0[i].pos[3].y = D_001828A0[i].pos[0].y + 32.0f);
        }
        if ((D_001828A0[i].pos[0].y < 96.0f) && (D_001828A0[i].pos[0].y > 64.0f)) {
            if (D_001828A0[i].col[0].color & 0xFF000000) {
                D_001828A0[i].col[0].color -= 0x08000000;
                D_001828A0[i].col[1].color = D_001828A0[i].col[0].color;
            }
        } else
            if ((D_001828A0[i].pos[0].y < 420.0f) && (D_001828A0[i].pos[0].y > 388.0f)) {
            if ((D_001828A0[i].col[0].color & 0xFF000000) != 0xFF000000) {
                D_001828A0[i].col[0].color += 0x08000000;
                D_001828A0[i].col[1].color = D_001828A0[i].col[0].color;
            }
        }
        if ((D_001828A0[i].pos[2].y < 96.0f) && (D_001828A0[i].pos[2].y > 64.0f)) {
            if (D_001828A0[i].col[2].color & 0xFF000000) {
                D_001828A0[i].col[2].color -= 0x08000000;
                D_001828A0[i].col[3].color = D_001828A0[i].col[2].color;
            }
        } else
            if ((D_001828A0[i].pos[2].y < 420.0f) && (D_001828A0[i].pos[2].y > 388.0f)) {
            if ((D_001828A0[i].col[2].color & 0xFF000000) != 0xFF000000) {
                D_001828A0[i].col[2].color += 0x08000000;
                D_001828A0[i].col[3].color = D_001828A0[i].col[2].color;
            }
        }
        (*((void (**)(s32)) njSetTextureNumSlot))(i);
        (*((void (**)(Quad17D278 *, s32, u32, f32)) njDrawPolygon2DSlot))(&quad, 4, 0x80000060, 0.06666667f);
    }
}
