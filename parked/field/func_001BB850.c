/* Score 2248: 2 instructions shorter than the disc. */
/* Score about 2250, 8 bytes short: the disc keeps 0.0 in a saved float register for the quads' corners; the rest is register choice. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    s32 state; /* 0: none; 1: opening; 2: closing; 3: closed */
    s32 frames;
    f32 fromShade;
    f32 x; /* the hole's middle and half size */
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    f32 toShade;
    f32 fromX;
    f32 fromY;
    f32 fromHalfWidth;
    f32 fromHalfHeight;
} Spotlight;

typedef struct {
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    f32 u1;
    f32 v1;
    f32 u2;
    f32 v2;
} Quad;

#define njControl3D (*(void (**)(s32))0x100A68)
#define njColorBlending (*(void (**)(s32))0x100884)
#define njSetTexture (*(void (**)(NJS_TEXLIST *))0x100A14)
#define njSetTextureColor (*(void (**)(s32, u32))0x1009F4)
#define njSin (*(f32 (**)(s32))0x100598)
#define njDrawQuadTexture (*(void (**)(Quad *, f32))0x100600)
#define njQuadEnd (*(void (**)(void))0x100880)

extern NJS_TEXLIST D_002397C0;

/* shades the screen around a soft hole that slides to where it points */
void func_001BB850(Spotlight *light) {
    Quad quad;
    u32 color;
    f32 rate;
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;

    if (light->frames > 0) {
        light->frames--;
        if (light->frames <= 0) {
            switch (light->state) {
            case 1:
                light->x = 320.0f;
                light->y = 240.0f;
                light->state = 0;
                light->fromShade = 0.0f;
                light->halfWidth = 600.0f;
                light->halfHeight = 600.0f;
                break;
            case 2:
                light->state = 3;
                break;
            }
        }
    }
    njControl3D(1);
    njColorBlending(1);
    color = 0xA0FFFFFF;
    if (light->frames > 0) {
        color = ((s32)(((light->toShade - light->fromShade) * (light->frames * 0.0625f) + light->fromShade) * 160.0f) << 24) | 0xFFFFFF;
    }
    njSetTexture(&D_002397C0);
    njSetTextureColor(3, color);
    if (light->frames > 0) {
        rate = (njSin(light->frames << 11) + 1.0f) * 0.5f;
        x = (light->x - light->fromX) * rate + light->fromX;
        y = (light->y - light->fromY) * rate + light->fromY;
        halfWidth = (light->halfWidth - light->fromHalfWidth) * rate + light->fromHalfWidth;
        halfHeight = (light->halfHeight - light->fromHalfHeight) * rate + light->fromHalfHeight;
    } else {
        halfHeight = light->halfHeight;
        y = light->y;
        x = light->x;
        halfWidth = light->halfWidth;
    }
    top = y - halfHeight;
    bottom = y + halfHeight;
    left = x - halfWidth;
    right = x + halfWidth;
    quad.y1 = 0.0f;
    quad.x1 = 0.0f;
    quad.x2 = 640.0f;
    quad.y2 = top;
    quad.u1 = 0.0625f;
    quad.u2 = 0.1875f;
    quad.v1 = 0.0625f;
    quad.v2 = 0.1875f;
    njDrawQuadTexture(&quad, (1.0f / 1.22f));
    quad.y1 = bottom;
    quad.y2 = 480.0f;
    njDrawQuadTexture(&quad, (1.0f / 1.22f));
    quad.x1 = 0.0f;
    quad.x2 = left;
    quad.y1 = top;
    quad.y2 = bottom;
    njDrawQuadTexture(&quad, (1.0f / 1.22f));
    quad.x2 = 640.0f;
    quad.x1 = right;
    njDrawQuadTexture(&quad, (1.0f / 1.22f));
    quad.x1 = left;
    quad.x2 = x;
    quad.y2 = y;
    quad.y1 = top;
    quad.u1 = 0.25f;
    quad.u2 = 0.984375f;
    quad.v1 = 0.25f;
    quad.v2 = 0.984375f;
    njDrawQuadTexture(&quad, (1.0f / 1.22f));
    quad.y1 = bottom;
    njDrawQuadTexture(&quad, (1.0f / 1.22f));
    quad.x1 = right;
    njDrawQuadTexture(&quad, (1.0f / 1.22f));
    quad.y1 = top;
    njDrawQuadTexture(&quad, (1.0f / 1.22f));
    njQuadEnd();
    njControl3D(0);
}
