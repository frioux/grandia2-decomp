/* The full-screen fade to and from black. */
#include "common.h"
#include "title_menu.h"
#include "slots.h"

/* a corner of the quad drawn over the screen */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Vertex;

extern ScreenFade titleFade;
extern u8 *gTitleWorkBuffer;

void FadeSet(s32 color, f32 alpha) {
    titleFade.color = color;
    titleFade.alpha = alpha;
}

void FadeGet(s32 *color, f32 *alpha) {
    *color = titleFade.color;
    *alpha = titleFade.alpha;
}

void FadeBegin(s32 mode) {
    switch (mode) {
    case 0: /* in, from black */
        titleFade.active = 1;
        titleFade.step = -0.06f;
        titleFade.target = 0.0f;
        break;
    case 1: /* out, to black */
        titleFade.active = 1;
        titleFade.target = 1.0f;
        titleFade.step = 0.06f;
        break;
    }
}

/* steps the fade and draws it over everything */
void FadeDraw(ScreenFade *p) {
    f32 f;
    s32 a;
    Vertex *v;
    u32 color;
    f32 rhw;

    if (p->active != 0) {
        if (titleFade.alpha != titleFade.target) {
            titleFade.alpha += titleFade.step;
        }
        if (titleFade.alpha >= 1.0f) {
            titleFade.alpha = 1.0f;
        }
        if (titleFade.alpha <= 0.0f) {
            titleFade.alpha = 0.0f;
        }
        v = (Vertex *)(gTitleWorkBuffer + 0xE000);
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
                njDrawPolygon(v, 4, 0);
            } else {
                njColorBlendingMode(0, 8);
                njColorBlendingMode(1, 6);
                njDrawPolygon(v, 4, 1);
            }
        }
    }
}
