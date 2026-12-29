/* The full-screen fade to and from black. */
#include "common.h"
#include "slots.h"

typedef struct {
    s32 active;
    f32 alpha;
    f32 depth;
    u32 color;
    f32 target;
    f32 step;
} ScreenFade;

extern ScreenFade endingFade;

/* never asked for */
s32 EndingSoftResetRequested(void) {
    return 0;
}

void FadeSet(s32 color, f32 alpha) {
    endingFade.color = color;
    endingFade.alpha = alpha;
}

void FadeGet(s32 *color, f32 *alpha) {
    *color = endingFade.color;
    *alpha = endingFade.alpha;
}

void FadeBegin(s32 mode) {
    switch (mode) {
    case 0:
        endingFade.active = 1;
        endingFade.step = -0.06f;
        endingFade.target = 0.0f;
        break;
    case 1:
        endingFade.active = mode;
        endingFade.target = 1.0f;
        endingFade.step = 0.02f;
        break;
    }
}

typedef struct {
    s32 active;
    f32 alpha;
    f32 depth;
    u32 color;
} Flash;
typedef struct {
    f32 x;
    f32 y;
    f32 q;
    u32 color;
} FlashVertex;
typedef struct {
    u8 unk0[0x2000];
    FlashVertex v[4];
} FlashPacket;
extern FlashPacket *gEndingWorkBuffer;

/* steps the fade and draws it over everything */
void FadeDraw(Flash *f) {
    FlashPacket *p;
    FlashVertex *v;
    u32 alpha;
    u32 color;
    f32 q;
    if (f->active != 0) {
        if (endingFade.alpha != endingFade.target) {
            endingFade.alpha += endingFade.step;
        }
        if (endingFade.alpha >= 1.0f) {
            endingFade.alpha = 1.0f;
        }
        if (endingFade.alpha <= 0.0f) {
            endingFade.alpha = 0.0f;
        }
        p = gEndingWorkBuffer;
        v = p->v;
        alpha = (s32)(f->alpha * 255.0f);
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
                (*(s32 (**)(FlashVertex *, s32, s32))njDrawPolygonSlot)(v, 4, 0);
            } else {
                njColorBlendingMode(0, 8);
                njColorBlendingMode(1, 6);
                (*(s32 (**)(FlashVertex *, s32, s32))njDrawPolygonSlot)(v, 4, 1);
            }
        }
    }
}
