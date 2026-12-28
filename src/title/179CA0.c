#include "common.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    f32 fade;
    f32 fadeStep;
} Unk00187B08;

extern Unk00187B08 D_00187B08;

void func_00179CA0(s32 a, f32 b) {
    D_00187B08.unkC = a;
    D_00187B08.unk4 = b;
}

void func_00179CB8(s32 *a, f32 *b) {
    *a = D_00187B08.unkC;
    *b = D_00187B08.unk4;
}

void func_00179CD8(s32 mode) {
    switch (mode) {
    case 0:
        D_00187B08.unk0 = 1;
        D_00187B08.fadeStep = -0.06f;
        D_00187B08.fade = 0.0f;
        break;
    case 1:
        D_00187B08.unk0 = 1;
        D_00187B08.fade = 1.0f;
        D_00187B08.fadeStep = 0.06f;
        break;
    }
}

typedef struct {
    s32 active;
    f32 alpha;
    f32 w;
    u32 color;
} FadeParam;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Vertex;

extern u8 *D_0018BA7C;

#define SetState (*(void (**)(s32, s32))0x100588)

void func_00179D40(FadeParam *p) {
    f32 f;
    s32 a;
    Vertex *v;
    u32 color;
    f32 rhw;

    if (p->active != 0) {
        if (D_00187B08.unk4 != D_00187B08.fade) {
            D_00187B08.unk4 += D_00187B08.fadeStep;
        }
        if (D_00187B08.unk4 >= 1.0f) {
            D_00187B08.unk4 = 1.0f;
        }
        if (D_00187B08.unk4 <= 0.0f) {
            D_00187B08.unk4 = 0.0f;
        }
        v = (Vertex *)(D_0018BA7C + 0xE000);
        a = p->alpha * 255.0f;
        if (a != 0) {
            if ((u32)a >= 0x100) {
                a = 0xFF;
            }
            rhw = 1.0f / p->w;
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
