#include "common.h"
#include "field_draw.h"
#include "slots.h"

extern void MenuMemberPanelsMove();
extern void MenuDrawMemberPanels();
extern s32 gMenuMemberPanelFlags;
#define njDrawTriangle2DFn (((void (**)(NJS_POINT2COL *, s32, f32, u32))njDrawTriangle2DSlot)[0])

void MenuMemberPanelsUpdate(void) {
    MenuMemberPanelsMove();
    MenuDrawMemberPanels();
}

void MenuMemberPanelsRedraw(void) {
    s32 temp_new;
    temp_new = gMenuMemberPanelFlags & 0x1000;
    if ((!temp_new) && (gMenuMemberPanelFlags & 4)) {
        MenuDrawMemberPanels();
    }
}

typedef struct {
    u8 unk0[0x14];
    f32 x0, y0;
    u8 unk1C[0x10];
    f32 x1, y1;
    f32 x2, y2;
    s32 unk3C;
    f32 x3, y3;
    u8 unk48[0x2C];
} QuadTextureEx;

void DrawScrollScaled(QuadTextureEx *quad) {
    QuadTextureEx copy = *quad;
    f32 x = gScreenScale[gScreenScaleIndex].x;
    f32 y = gScreenScale[gScreenScaleIndex].y;

    copy.x1 *= x;
    copy.x2 *= x;
    copy.x0 *= x;
    copy.x3 *= x;
    copy.y1 *= y;
    copy.y2 *= y;
    copy.y0 *= y;
    copy.y3 *= y;
    (*(void (**)(QuadTextureEx *))njDrawScrollSlot)(&copy);
}

void DrawScrollScaledSpriteY(QuadTextureEx *quad) {
    QuadTextureEx copy = *quad;
    f32 x = gScreenScale[gScreenScaleIndex].x;
    f32 y = gScreenScale[gScreenScaleIndex].spriteY;

    copy.x1 *= x;
    copy.x2 *= x;
    copy.x0 *= x;
    copy.x3 *= x;
    copy.y1 *= y;
    copy.y2 *= y;
    copy.y0 *= y;
    copy.y3 *= y;
    (*(void (**)(QuadTextureEx *))njDrawScrollSlot)(&copy);
}

void DrawTriangle2DScaled(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr) {
    NJS_POINT2 *p = poly->p;
    u32 i;

    for (i = 0; i < poly->num; i++) {
        f32 x = gScreenScale[gScreenScaleIndex].x;
        f32 y = gScreenScale[gScreenScaleIndex].y;

        p->x *= x;
        p->y *= y;
        p++;
    }
    (*(void (**)(NJS_POINT2COL *, s32, f32, u32))njDrawTriangle2DSlot)(poly, n, pri, attr);
}

void DrawTriangle2DScaledSpriteY(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr) {
    NJS_POINT2 *p = poly->p;
    u32 i;

    for (i = 0; i < poly->num; i++) {
        f32 x = gScreenScale[gScreenScaleIndex].x;
        f32 y = gScreenScale[gScreenScaleIndex].spriteY;

        p->x *= x;
        p->y *= y;
        p++;
    }
    (*(void (**)(NJS_POINT2COL *, s32, f32, u32))njDrawTriangle2DSlot)(poly, n, pri, attr);
}

/* a screen-scaled triangle, drawn again around itself to thicken it */
void DrawTriangle2DOutlineScaled(NJS_POINT2COL *poly, s32 thick, f32 pri, f32 offset) {
    NJS_POINT2 points[4];
    f32 *scale = &gScreenScale[0].x;
    f32 sx = scale[gScreenScaleIndex * 5];
    f32 sy = (&gScreenScale[0].x)[gScreenScaleIndex * 5 + 1];
    NJS_POINT2 *source = poly->p;
    NJS_POINT2 *to;
    NJS_POINT2 *from;
    s32 i;

    for (i = 0, from = source, to = points; i < 4; i++, to++, from++) {
        to->x = from->x * sx;
        to->y = from->y * sy;
    }
    poly->p = points;
    for (i = 0, to = points; i < 2; i++, to++) {
        to->x += offset;
    }
    njDrawTriangle2DFn(poly, 2, pri, 0x80000062);
    if (thick != 0) {
        for (i = 0, to = points; i < 4; i++, to++) {
            to->x += 1.0f;
        }
        njDrawTriangle2DFn(poly, 2, pri, 0x80000062);
        for (i = 0, to = points; i < 4; i++, to++) {
            to->y += 1.0f;
        }
        njDrawTriangle2DFn(poly, 2, pri, 0x80000062);
        for (i = 0, to = points; i < 4; i++, to++) {
            to->x -= 1.0f;
        }
        njDrawTriangle2DFn(poly, 2, pri, 0x80000062);
    }
    poly->p = source;
}
