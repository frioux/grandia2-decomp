#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct  {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Quad;
typedef struct  {
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
} Hole;
typedef struct  {
    s32 unk0;
    s32 timer;
    f32 fromAlpha;
    Hole to;
    f32 toAlpha;
    Hole from;
} Focus;

void TutorialSpotlightDraw(Focus *focus) {
    Quad quad;
    u32 color;
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    SLOT(void (*)(s32), 0x100A68)(1);
    SLOT(void (*)(s32), 0x100884)(1);
    color = 0xA0FFFFFF;
    if (focus->timer > 0) {
        color = 0xFFFFFF;
        color = ((s32)(((focus->toAlpha - focus->fromAlpha) * (focus->timer * 0.0625f) + focus->fromAlpha) * 160.0f) << 24) | color;
    }
    SLOT(void (*)(s32, u32), 0x1009F4)(3, color);
    if (focus->timer <= 0) {
        x = focus->to.x;
        y = focus->to.y;
        halfWidth = focus->to.halfWidth;
        halfHeight = focus->to.halfHeight;
    } else {
        f32 t = (SLOT(f32 (*)(s32), 0x100598)(focus->timer << 11) + 1.0f) * 0.5f;
        x = ((focus->to.x - focus->from.x) * t) + focus->from.x;
        y = ((focus->to.y - focus->from.y) * t) + focus->from.y;
        halfWidth = ((focus->to.halfWidth - focus->from.halfWidth) * t) + focus->from.halfWidth;
        halfHeight = ((focus->to.halfHeight - focus->from.halfHeight) * t) + focus->from.halfHeight;
    }
    quad.x0 = quad.y0 = 0.0f;
    quad.u0 = quad.v0 = 0.0625f;
    quad.u1 = quad.v1 = 0.1875f;
    quad.x1 = 640.0f;
    quad.y1 = y - halfHeight;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.y0 = y + halfHeight;
    quad.y1 = 480.0f;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.x0 = 0.0f;
    quad.x1 = x - halfWidth;
    quad.y0 = y - halfHeight;
    quad.y1 = y + halfHeight;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.x1 = 640.0f;
    quad.x0 = x + halfWidth;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.x0 = x - halfWidth;
    quad.x1 = x;
    quad.y1 = y;
    quad.y0 = y - halfHeight;
    quad.u0 = quad.v0 = 0.25f;
    quad.u1 = quad.v1 = 0.984375f;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.y0 = y + halfHeight;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.x0 = x + halfWidth;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.y0 = y - halfHeight;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    SLOT(void (*)(void), 0x100880)();
    SLOT(void (*)(s32), 0x100A68)(0);
}
