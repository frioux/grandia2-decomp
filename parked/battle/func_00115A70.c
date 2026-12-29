/* Parked: score 260. The constants of the uv stores are loaded after the positions rather than before. */
#include "common.h"


typedef struct  {
    s32 state;
    u32 color;
} Fade00115A70;
typedef struct  {
    s32 u : 16;
    s32 v : 16;
} Uv00115A70;
typedef struct  {
    s32 position;
    s32 color;
    s32 uv;
} Quad00115A70;
extern Fade00115A70 *btlScreenEffectFade;
extern u8 btlScreenFxTexList[];
extern void BtlKeyListAlloc8(Quad00115A70 *, s32);
extern void BtlDrawTriangle2D(Quad00115A70 *, f32, s32, u32);
extern void BtlKeyListFree8(Quad00115A70 *);

void FrameEffectBlurDraw(void) {
    Fade00115A70 *fade = btlScreenEffectFade;
    Quad00115A70 quad;
    s32 i;
    ((void (*)(s32)) (*((s32 *) 0x100A68)))(0);
    ((s32 (*)(void *)) (*((s32 *) 0x100A14)))(btlScreenFxTexList);
    ((s32 (*)(s32)) (*((s32 *) 0x100A24)))(0);
    switch (fade->state) {
        case 0:
            fade->color = 0xFFFFFFFF;
            ((void (*)(s32)) (*((s32 *) 0x1008E4)))(0);
            fade->state++;
        case 1:
            if (fade->color > 0xFF606060) {
            fade->color += 0xFFFDFDFE;
        }
            BtlKeyListAlloc8(&quad, 4);
            ((f32 *) quad.position)[0] = 0.0f;
            ((f32 *) quad.position)[1] = 0.0f;
            ((f32 *) quad.position)[2] = 640.0f;
            ((f32 *) quad.position)[3] = 0.0f;
            ((f32 *) quad.position)[4] = 0.0f;
            ((f32 *) quad.position)[5] = 480.0f;
            ((f32 *) quad.position)[7] = 480.0f;
            ((f32 *) quad.position)[6] = 640.0f;
            do {
            } while (0);
            ((Uv00115A70 *) quad.uv)[0].u = 0;
            ((Uv00115A70 *) quad.uv)[0].v = 0;
            ((Uv00115A70 *) quad.uv)[1].u = 160;
            ((Uv00115A70 *) quad.uv)[1].v = 0;
            ((Uv00115A70 *) quad.uv)[2].u = 0;
            ((Uv00115A70 *) quad.uv)[2].v = 240;
            ((Uv00115A70 *) quad.uv)[3].u = 160;
            ((Uv00115A70 *) quad.uv)[3].v = 240;
            for (i = 0; i < 4; i++) {
            ((u32 *) quad.color)[i] = fade->color;
        }
            BtlDrawTriangle2D(&quad, -3.0f, 2, 0x80000022);
            BtlKeyListFree8(&quad);
            break;
    }
    ((void (*)(s32)) (*((s32 *) 0x100A68)))(1);
}
