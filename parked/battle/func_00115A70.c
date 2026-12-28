/* Parked: score about 1350. The uv stores reload the pointer on the disc and come after the positions. */
#include "common.h"


typedef struct {
    s32 state;
    u32 color;
} Fade00115A70;

typedef struct {
    s32 u : 16;
    s32 v : 16;
} Uv00115A70;

typedef struct {
    s32 position;
    s32 color;
    s32 uv;
} Quad00115A70;

extern Fade00115A70 *D_0016CBD4;
extern u8 D_0016CBE8[];
extern void func_0010B0B0(Quad00115A70 *, s32);
extern void func_0010DEB8(Quad00115A70 *, f32, s32, u32);
extern void func_0010B130(Quad00115A70 *);

/* Draws the screen fading out of white. */
void func_00115A70(void) {
    Fade00115A70 *fade = D_0016CBD4;
    Quad00115A70 quad;
    s32 i;

    (*(void (**)(s32))0x100A68)(0);
    (*(s32 (**)(void *))0x100A14)(D_0016CBE8);
    (*(void (**)(s32))0x100A24)(0);
    switch (fade->state) {
    case 0:
        fade->color = 0xFFFFFFFF;
        (*(void (**)(s32))0x1008E4)(0);
        fade->state++;
    case 1:
        if (fade->color > 0xFF606060) {
            fade->color += 0xFFFDFDFE;
        }
        func_0010B0B0(&quad, 4);
//{
//P
        ((f32 *)quad.position)[0] = 0.0f;
        ((f32 *)quad.position)[1] = 0.0f;
        ((f32 *)quad.position)[2] = 640.0f;
        ((f32 *)quad.position)[3] = 0.0f;
        ((f32 *)quad.position)[4] = 0.0f;
        ((f32 *)quad.position)[5] = 480.0f;
        ((f32 *)quad.position)[6] = 640.0f;
        ((f32 *)quad.position)[7] = 480.0f;
//E
        ((Uv00115A70 *)quad.uv)[0].u = 0;
        ((Uv00115A70 *)quad.uv)[0].v = 0;
        ((Uv00115A70 *)quad.uv)[1].u = 160;
        ((Uv00115A70 *)quad.uv)[1].v = 0;
        ((Uv00115A70 *)quad.uv)[2].u = 0;
        ((Uv00115A70 *)quad.uv)[2].v = 240;
        ((Uv00115A70 *)quad.uv)[3].u = 160;
        ((Uv00115A70 *)quad.uv)[3].v = 240;
//|
        ((f32 *)quad.position)[0] = 0.0f;
        ((f32 *)quad.position)[1] = 0.0f;
        ((f32 *)quad.position)[2] = 640.0f;
        ((f32 *)quad.position)[3] = 0.0f;
        ((f32 *)quad.position)[4] = 0.0f;
        ((f32 *)quad.position)[5] = 480.0f;
        ((f32 *)quad.position)[6] = 640.0f;
        ((f32 *)quad.position)[7] = 480.0f;
        ((Uv00115A70 *)quad.uv)[0].u = 0;
        ((Uv00115A70 *)quad.uv)[0].v = 0;
        ((Uv00115A70 *)quad.uv)[1].u = 160;
        ((Uv00115A70 *)quad.uv)[1].v = 0;
        ((Uv00115A70 *)quad.uv)[2].u = 0;
        ((Uv00115A70 *)quad.uv)[2].v = 240;
        ((Uv00115A70 *)quad.uv)[3].u = 160;
        ((Uv00115A70 *)quad.uv)[3].v = 240;
//|
        ((Uv00115A70 *)quad.uv)[0].u = 0;
        ((Uv00115A70 *)quad.uv)[0].v = 0;
        ((Uv00115A70 *)quad.uv)[1].u = 160;
        ((Uv00115A70 *)quad.uv)[1].v = 0;
        ((Uv00115A70 *)quad.uv)[2].u = 0;
        ((Uv00115A70 *)quad.uv)[2].v = 240;
        ((Uv00115A70 *)quad.uv)[3].u = 160;
        ((Uv00115A70 *)quad.uv)[3].v = 240;
        ((f32 *)quad.position)[0] = 0.0f;
        ((f32 *)quad.position)[1] = 0.0f;
        ((f32 *)quad.position)[2] = 640.0f;
        ((f32 *)quad.position)[3] = 0.0f;
        ((f32 *)quad.position)[4] = 0.0f;
        ((f32 *)quad.position)[5] = 480.0f;
        ((f32 *)quad.position)[6] = 640.0f;
        ((f32 *)quad.position)[7] = 480.0f;
//}
        for (i = 0; i < 4; i++) {
            ((u32 *)quad.color)[i] = fade->color;
        }
        func_0010DEB8(&quad, -3.0f, 2, 0x80000022);
        func_0010B130(&quad);
        break;
    }
    (*(void (**)(s32))0x100A68)(1);
}
