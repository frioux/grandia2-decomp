#include "common.h"
#include "slots.h"


typedef struct {
    s32 state;
    u32 color;
} Fade00115A70;
typedef union { s32 all; struct { s16 u, v; } s; } Uv00115A70;
typedef struct {
    s32 position;
    s32 color;
    s32 uv;
} Quad00115A70;
extern Fade00115A70 *btlScreenEffectFade;
extern u8 btlScreenFxTexList[];
extern void Point2ColTexAlloc(Quad00115A70 *, s32);
extern void BtlDrawTriangle2D(Quad00115A70 *, f32, s32, u32);
extern void Point2ColTexFree(Quad00115A70 *);

void FrameEffectBlurDraw(void) {
    Fade00115A70 *fade = btlScreenEffectFade;
    Quad00115A70 quad;
    s32 i;
    ((void (*)(s32))*(s32 *)njTextureFilterModeSlot)(0);
    ((s32 (*)(void *))*(s32 *)njSetTextureSlot)(btlScreenFxTexList);
    ((s32 (*)(s32))*(s32 *)njSetTextureNumSlot)(0);
    switch (fade->state) {
        case 0:
            fade->color = 0xFFFFFFFF;
            ((void (*)(s32))*(s32 *)njRenderTextureNumSlot)(0);
            fade->state++;
        case 1:
            if (fade->color > 0xFF606060) {
            fade->color += 0xFFFDFDFE;
        }
            Point2ColTexAlloc(&quad, 4);
            ((f32 *)quad.position)[0] = 0.0f;
            ((f32 *)quad.position)[1] = 0.0f;
            ((f32 *)quad.position)[2] = 640.0f;
            ((f32 *)quad.position)[3] = 0.0f;
            ((f32 *)quad.position)[4] = 0.0f;
            ((f32 *)quad.position)[5] = 480.0f;
            ((f32 *)quad.position)[6] = 640.0f;
            ((f32 *)quad.position)[7] = 480.0f;
            ((Uv00115A70 *)quad.uv)[0].s.u = 0;
            ((Uv00115A70 *)quad.uv)[0].s.v = 0;
            ((Uv00115A70 *)quad.uv)[1].s.u = 160;
            ((Uv00115A70 *)quad.uv)[1].s.v = 0;
            ((Uv00115A70 *)quad.uv)[2].s.u = 0;
            ((Uv00115A70 *)quad.uv)[2].s.v = 240;
            ((Uv00115A70 *)quad.uv)[3].s.u = 160;
            ((Uv00115A70 *)quad.uv)[3].s.v = 240;
            for (i = 0; i < 4; i++) {
            ((u32 *)quad.color)[i] = fade->color;
        }
            BtlDrawTriangle2D(&quad, -3.0f, 2, 0x80000022);
            Point2ColTexFree(&quad);
            break;
    }
    ((void (*)(s32))*(s32 *)njTextureFilterModeSlot)(1);
}
