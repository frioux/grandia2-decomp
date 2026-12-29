/* Score 1518: one saved float register and the quad setup order differ. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    s32 state;
    s32 frames;
    f32 fromShade;
    f32 x;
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

extern NJS_TEXLIST gMsgTexList;

void DrawSpotlightQuad(Spotlight *light) {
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
    (*(void (**)(s32))njTextureFilterModeSlot)(1);
    njQuadTextureStart(1);
    color = 0xA0FFFFFF;
    if (light->frames > 0) {
        color = (((s32) ((((light->toShade - light->fromShade) * (light->frames * 0.0625f)) + light->fromShade) * 160.0f)) << 24) | 0xFFFFFF;
    }
    (*(void (**)(NJS_TEXLIST *))njSetTextureSlot)(&gMsgTexList);
    njSetQuadTexture(3, color);
    if (light->frames <= 0) {
        halfHeight = light->halfHeight;
        y = light->y;
        x = light->x;
        halfWidth = light->halfWidth;
    } else {
        rate = (njCos(light->frames << 11) + 1.0f) * 0.5f;
        halfHeight = ((light->halfHeight - light->fromHalfHeight) * rate) + light->fromHalfHeight;
        y = ((light->y - light->fromY) * rate) + light->fromY;
        halfWidth = ((light->halfWidth - light->fromHalfWidth) * rate) + light->fromHalfWidth;
        x = ((light->x - light->fromX) * rate) + light->fromX;
    }
    top = y - halfHeight;
    bottom = y + halfHeight;
    left = x - halfWidth;
    right = x + halfWidth;
    quad.y1 = 0.0f;
    quad.x1 = 0.0f;
    quad.y2 = top;
    quad.v1 = 0.0625f;
    quad.v2 = 0.1875f;
    quad.u1 = 0.0625f;
    quad.u2 = 0.1875f;
    quad.x2 = 640.0f;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.y1 = bottom;
    quad.y2 = 480.0f;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.y2 = bottom;
    quad.x1 = 0.0f;
    quad.x2 = left;
    quad.y1 = top;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.x2 = 640.0f;
    quad.x1 = right;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.x1 = left;
    quad.x2 = x;
    quad.y2 = y;
    quad.y1 = top;
    quad.v1 = 0.25f;
    quad.v2 = 0.984375f;
    quad.u1 = 0.25f;
    quad.u2 = 0.984375f;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.y1 = bottom;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.x1 = right;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.y1 = top;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    njQuadTextureEnd();
    (*(void (**)(s32))njTextureFilterModeSlot)(0);
}
