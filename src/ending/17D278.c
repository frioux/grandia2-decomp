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
extern u8 endingTextTexList[];
extern u32 gEndingLineNumber;
extern u32 D_00182894;
extern u32 D_00182898;
extern Line17D278 gEndingLineQuads[];

void EndingDrawLines(void) {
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
    if (((s32) gEndingLineNumber) >= 2) {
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
    (*((void (**)(u8 *)) njSetTextureSlot))(endingTextTexList);
    for (i = 0; i < 0x18; i++) {
        quad.pos = gEndingLineQuads[i].pos;
        quad.col = gEndingLineQuads[i].col;
        quad.uv = gEndingLineQuads[i].uv;
        quad.count = 4;
        if ((D_0017FA04 < 0xB) || ((i != ((((s32) gEndingLineNumber) % 24) - 1)) && (i != ((((s32) gEndingLineNumber) % 24) - 2)))) {
            if (D_0017FC34 == 1) {
                gEndingLineQuads[i].pos[0].y = (gEndingLineQuads[i].pos[1].y = gEndingLineQuads[i].pos[0].y - 1.2f);
            } else {
                gEndingLineQuads[i].pos[0].y = (gEndingLineQuads[i].pos[1].y = gEndingLineQuads[i].pos[0].y - 1.0f);
            }
                gEndingLineQuads[i].pos[2].y = (gEndingLineQuads[i].pos[3].y = gEndingLineQuads[i].pos[0].y + 32.0f);
        }
        if ((gEndingLineQuads[i].pos[0].y < 96.0f) && (gEndingLineQuads[i].pos[0].y > 64.0f)) {
            if (gEndingLineQuads[i].col[0].color & 0xFF000000) {
                gEndingLineQuads[i].col[0].color -= 0x08000000;
                gEndingLineQuads[i].col[1].color = gEndingLineQuads[i].col[0].color;
            }
        } else
            if ((gEndingLineQuads[i].pos[0].y < 420.0f) && (gEndingLineQuads[i].pos[0].y > 388.0f)) {
            if ((gEndingLineQuads[i].col[0].color & 0xFF000000) != 0xFF000000) {
                gEndingLineQuads[i].col[0].color += 0x08000000;
                gEndingLineQuads[i].col[1].color = gEndingLineQuads[i].col[0].color;
            }
        }
        if ((gEndingLineQuads[i].pos[2].y < 96.0f) && (gEndingLineQuads[i].pos[2].y > 64.0f)) {
            if (gEndingLineQuads[i].col[2].color & 0xFF000000) {
                gEndingLineQuads[i].col[2].color -= 0x08000000;
                gEndingLineQuads[i].col[3].color = gEndingLineQuads[i].col[2].color;
            }
        } else
            if ((gEndingLineQuads[i].pos[2].y < 420.0f) && (gEndingLineQuads[i].pos[2].y > 388.0f)) {
            if ((gEndingLineQuads[i].col[2].color & 0xFF000000) != 0xFF000000) {
                gEndingLineQuads[i].col[2].color += 0x08000000;
                gEndingLineQuads[i].col[3].color = gEndingLineQuads[i].col[2].color;
            }
        }
        (*((void (**)(s32)) njSetTextureNumSlot))(i);
        (*((void (**)(Quad17D278 *, s32, u32, f32)) njDrawPolygon2DSlot))(&quad, 4, 0x80000060, 0.06666667f);
    }
}
