#include "common.h"
#include "title_menu.h"

extern ScreenFade D_00187B08;

void func_00179CA0(s32 color, f32 alpha) {
    D_00187B08.color = color;
    D_00187B08.alpha = alpha;
}

void func_00179CB8(s32 *color, f32 *alpha) {
    *color = D_00187B08.color;
    *alpha = D_00187B08.alpha;
}

void func_00179CD8(s32 mode) {
    switch (mode) {
    case 0:
        D_00187B08.active = 1;
        D_00187B08.step = -0.06f;
        D_00187B08.target = 0.0f;
        break;
    case 1:
        D_00187B08.active = 1;
        D_00187B08.target = 1.0f;
        D_00187B08.step = 0.06f;
        break;
    }
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Vertex;

extern u8 *D_0018BA7C;

#define SetState (*(void (**)(s32, s32))0x100588)

void func_00179D40(ScreenFade *p) {
    f32 f;
    s32 a;
    Vertex *v;
    u32 color;
    f32 rhw;

    if (p->active != 0) {
        if (D_00187B08.alpha != D_00187B08.target) {
            D_00187B08.alpha += D_00187B08.step;
        }
        if (D_00187B08.alpha >= 1.0f) {
            D_00187B08.alpha = 1.0f;
        }
        if (D_00187B08.alpha <= 0.0f) {
            D_00187B08.alpha = 0.0f;
        }
        v = (Vertex *)(D_0018BA7C + 0xE000);
        a = p->alpha * 255.0f;
        if (a != 0) {
            if ((u32)a >= 0x100) {
                a = 0xFF;
            }
            rhw = 1.0f / p->depth;
            color = p->color | (a << 24);
            v[0].x = 0.0f;
            v[0].y = 0.0f;
            v[0].z = rhw;
            v[0].color = color;
            v[1].x = 0.0f;
            v[1].y = 480.0f;
            v[1].z = rhw;
            v[1].color = color;
            v[2].x = 640.0f;
            v[2].y = 0.0f;
            v[2].z = rhw;
            v[2].color = color;
            v[3].x = 640.0f;
            v[3].y = 480.0f;
            v[3].z = rhw;
            v[3].color = color;
            if (a == 0xFF) {
                (*(void (**)(Vertex *, s32, s32))0x1005E4)(v, 4, 0);
            } else {
                SetState(0, 8);
                SetState(1, 6);
                (*(void (**)(Vertex *, s32, s32))0x1005E4)(v, 4, 1);
            }
        }
    }
}
