#include "common.h"
#include "slots.h"

typedef struct {
    s32 active;
    f32 alpha;
    s32 unk8;
    s32 unkC;
    f32 target;
    f32 step;
} Fade17FAB0;

extern Fade17FAB0 D_0017FAB0;

void func_00179438(s32 mode) {
    switch (mode) {
    case 0:
        D_0017FAB0.active = 1;
        D_0017FAB0.step = -0.06f;
        D_0017FAB0.target = 0.0f;
        break;
    case 1:
        D_0017FAB0.active = mode;
        D_0017FAB0.target = 1.0f;
        D_0017FAB0.step = 0.02f;
        break;
    }
}

typedef struct {
    s32 active;
    f32 alpha;
    f32 depth;
    u32 color;
} Flash1794A0;
typedef struct {
    f32 x;
    f32 y;
    f32 q;
    u32 color;
} Vertex1794A0;
extern Fade17FAB0 D_0017FAB0;

typedef struct {
    u8 unk0[0x2000];
    Vertex1794A0 v[4];
} Packet1794A0;
extern Packet1794A0 *D_0018285C;

void func_001794A0(Flash1794A0 *f) {
    Packet1794A0 *p;
    Vertex1794A0 *v;
    u32 alpha;
    u32 color;
    f32 q;
    if (f->active != 0) {
        if (D_0017FAB0.alpha != D_0017FAB0.target) {
            D_0017FAB0.alpha += D_0017FAB0.step;
        }
        if (D_0017FAB0.alpha >= 1.0f) {
            D_0017FAB0.alpha = 1.0f;
        }
        if (D_0017FAB0.alpha <= 0.0f) {
            D_0017FAB0.alpha = 0.0f;
        }
        p = D_0018285C;
        v = p->v;
        alpha = (s32) (f->alpha * 255.0f);
        if ((s32)alpha != 0) {
            if (alpha > 0xFF) {
                alpha = 0xFF;
            }
            q = 1.0f / (-f->depth);
            color = f->color | (alpha << 24);
            p->v[0].x = 0.0f;
            p->v[0].y = 0.0f;
            p->v[0].q = q;
            p->v[0].color = color;
            p->v[1].x = 0.0f;
            p->v[1].y = 480.0f;
            p->v[1].q = q;
            p->v[1].color = color;
            p->v[2].x = 640.0f;
            p->v[2].y = 0.0f;
            p->v[2].q = q;
            p->v[2].color = color;
            p->v[3].x = 640.0f;
            p->v[3].y = 480.0f;
            p->v[3].q = q;
            p->v[3].color = color;
            if (alpha == 0xFF) {
                (*((s32 (**)(Vertex1794A0 *, s32, s32)) njDrawPolygonSlot))(v, 4, 0);
            } else {
                njColorBlendingMode(0, 8);
                njColorBlendingMode(1, 6);
                (*((s32 (**)(Vertex1794A0 *, s32, s32)) njDrawPolygonSlot))(v, 4, 1);
            }
        }
    }
}
