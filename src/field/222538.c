#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} FadeVertex;

typedef struct {
    s32 active;
    f32 level;
    f32 z;
    s32 rgb;
} FadeState;

extern FadeVertex *gFieldWorkBuffer;
typedef struct {
    s32 level;
} FadeAlpha;

typedef union {
    s32 level;
    u8 bytes[4];
} FadeAlphaBytes;

extern FadeAlpha gScreenFadeAlpha;

void ScreenFadeDraw(FadeState *fade) {
    FadeVertex *v;
    s32 color;
    f32 z;

    if (fade->active == 0) {
        return;
    }
    v = gFieldWorkBuffer;
    if ((gScreenFadeAlpha.level = fade->level * 255.0f) == 0) {
        return;
    }
    if (gScreenFadeAlpha.level >= 0x100) {
        gScreenFadeAlpha.level = 0xFF;
    }
    z = 1.0f / fade->z;
    color = fade->rgb | (gScreenFadeAlpha.level << 24);
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = z;
    v[0].color = color;
    v[1].x = 0.0f;
    v[1].y = 480.0f;
    v[1].z = z;
    v[1].color = color;
    v[2].x = 640.0f;
    v[2].y = 0.0f;
    v[2].z = z;
    v[2].color = color;
    v[3].x = 640.0f;
    v[3].y = 480.0f;
    v[3].z = z;
    v[3].color = color;
    if (((FadeAlphaBytes *) &gScreenFadeAlpha)->level == 0xFF) {
        (*(void (**)(FadeVertex *, s32, s32)) njDrawPolygonSlot)(v, 4, 0);
    } else {
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        (*(void (**)(FadeVertex *, s32, s32)) njDrawPolygonSlot)(v, 4, 1);
    }
}
