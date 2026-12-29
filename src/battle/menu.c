/* The battle's menu layer: its parts, their windows and the cursor frame. */
#include "common.h"
#include "ninja.h"
#include "slots.h"

#define Fade(value, alpha) (((value) & 0xFFFFFF) | ((s32)((s32)((value) >> 24) * (alpha)) << 24))

typedef struct {
    f32 width;
    f32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 depth;
    s32 style;
    u32 colors[4];
} Window;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    NJS_COLOR color;
} Vertex;

typedef struct {
    f32 x;
    f32 y;
    f32 right;
    f32 bottom;
    f32 u;
    f32 v;
    f32 u2;
    f32 v2;
} Quad;

typedef struct {
    f32 *points;
    u8 *colours;
    s32 used;
    s32 count;
} Shape;

typedef union {
    u32 value;
    u8 rgba[4];
} Colour;

typedef struct {
    Colour c[4];
} Colours;

extern void TextFontLoad();
extern void BtlUnitInfoInit();
extern void BtlCaptionInit();
extern void MessageInit();
extern void MenuTacticsInit();
extern void func_00116768();
extern void MessageExit();
extern s32 btlFlareTexList[];
extern void BtlUnitInfoUpdate();
extern void BtlCaptionUpdate();
extern void MessageUpdate();
extern void MenuTacticsAnimUpdate();
extern void BtlUnitInfoDraw();
extern void BtlCaptionDraw();
extern void MessageDraw();
extern void MenuTacticsDraw();
extern s32 btlFrameCount;
extern void BtlSortListAlloc(Shape *, s32);
extern Colour BtlMenuHueColor(f32);
extern void BtlDrawPolygon2D(Shape *, f32, s32, s32);
extern void BtlSortListFree(Shape *);

void BtlMenuInit(void) {
    BtlCaptionInit();
    BtlUnitInfoInit();
    MessageInit();
    MenuTacticsInit();
    TextFontLoad();
}

void BtlMenuExit(void) {
    MessageExit();
    func_00116768();
}

/* Draws a window: the shaded back, the four corners and the four edges. */
void WindowDraw(Window *window) {
    Vertex vertex[4];
    Quad quad;
    u32 c;
    f32 z;
    u32 color;

    if (window->alpha <= 0.0f) {
        return;
    }
    vertex[0].x = vertex[2].x = window->x - 2.0f;
    vertex[0].y = vertex[1].y = window->y - 2.0f;
    vertex[1].x = vertex[3].x = window->x + window->width + 2.0f;
    vertex[2].y = vertex[3].y = window->y + window->height + 2.0f;
    vertex[0].z = vertex[1].z = vertex[2].z = vertex[3].z = -1.0f / window->depth;
    c = window->colors[0];
    c = Fade(c, window->alpha);
    vertex[0].color.color = c;
    c = window->colors[1];
    c = Fade(c, window->alpha);
    vertex[1].color.color = c;
    c = window->colors[2];
    c = Fade(c, window->alpha);
    vertex[2].color.color = c;
    c = window->colors[3];
    c = Fade(c, window->alpha);
    vertex[3].color.color = c;
    njDrawPolygon(vertex, 4, 1);
    njSetTexture(btlFlareTexList);
    njQuadTextureStart(1);
    z = -1.0f / (window->depth + 0.01f);
    color = (u32)(window->alpha * 4278190080.0f) | 0xFFFFFF;
    njSetQuadTexture(window->style + 0x21, color);
    quad.u = quad.v = 0.01f;
    quad.u2 = quad.v2 = 0.5f;
    quad.x = window->x - 8.0f;
    quad.y = window->y - 8.0f;
    quad.right = quad.x + 16.0f;
    quad.bottom = quad.y + 16.0f;
    ((void (*)(Quad *, f32)) * (s32 *)njDrawQuadTextureSlot)(&quad, z);
    quad.x += window->width;
    quad.right = quad.x + 16.0f;
    quad.u = 0.5f;
    quad.u2 = 1.0f;
    ((void (*)(Quad *, f32)) * (s32 *)njDrawQuadTextureSlot)(&quad, z);
    quad.y += window->height;
    quad.bottom = quad.y + 16.0f;
    quad.v = 0.5f;
    quad.v2 = 1.0f;
    ((void (*)(Quad *, f32)) * (s32 *)njDrawQuadTextureSlot)(&quad, z);
    quad.x = window->x - 8.0f;
    quad.right = quad.x + 16.0f;
    quad.u = 0.0f;
    quad.u2 = 0.5f;
    ((void (*)(Quad *, f32)) * (s32 *)njDrawQuadTextureSlot)(&quad, z);
    quad.u = quad.v = 0.01f;
    quad.u2 = quad.v2 = 0.99f;
    njSetQuadTexture(window->style + 0x22, color);
    quad.x = window->x + 8.0f;
    quad.y = window->y - 16.0f;
    quad.right = quad.x + window->width - 16.0f;
    quad.bottom = quad.y + 16.0f;
    quad.u2 = (window->width - 16.0f) / 16.0f;
    ((void (*)(Quad *, f32)) * (s32 *)njDrawQuadTextureSlot)(&quad, z);
    njSetQuadTexture(window->style + 0x23, color);
    quad.y += window->height + 16.0f;
    quad.bottom = quad.y + 16.0f;
    ((void (*)(Quad *, f32)) * (s32 *)njDrawQuadTextureSlot)(&quad, z);
    njSetQuadTexture(window->style + 0x24, color);
    quad.x = window->x - 16.0f;
    quad.y = window->y + 8.0f;
    quad.right = quad.x + 16.0f;
    quad.bottom = quad.y + window->height - 16.0f;
    quad.u2 = 0.99f;
    quad.v2 = (window->height - 16.0f) / 16.0f;
    ((void (*)(Quad *, f32)) * (s32 *)njDrawQuadTextureSlot)(&quad, z);
    njSetQuadTexture(window->style + 0x25, color);
    quad.x += window->width + 16.0f;
    quad.right = quad.x + 16.0f;
    ((void (*)(Quad *, f32)) * (s32 *)njDrawQuadTextureSlot)(&quad, z);
    njQuadTextureEnd();
}

void BtlMenuUpdate(void) {
    BtlUnitInfoUpdate();
    BtlCaptionUpdate();
    MessageUpdate();
    MenuTacticsAnimUpdate();
}

void BtlMenuDraw(void) {
    BtlUnitInfoDraw();
    BtlCaptionDraw();
    MessageDraw();
    MenuTacticsDraw();
}

void BtlMenuDrawCursorFrame(f32 x, f32 y, f32 width, f32 height, f32 alpha, f32 depth) {
    Shape shape;
    f32 *xy;
    f32 grow;
    f32 tall;
    f32 right;
    f32 bottom;
    s32 a;

    BtlSortListAlloc(&shape, 4);
    ((Colours *)shape.colours)->c[0] = BtlMenuHueColor((f32)(btlFrameCount & 0x7F) * 512.0f);
    ((Colours *)shape.colours)->c[1] = BtlMenuHueColor((f32)((btlFrameCount + 0x20) & 0x7F) * 512.0f);
    ((Colours *)shape.colours)->c[2] = BtlMenuHueColor((f32)((btlFrameCount + 0x40) & 0x7F) * 512.0f);
    ((Colours *)shape.colours)->c[3] = BtlMenuHueColor((f32)((btlFrameCount + 0x60) & 0x7F) * 512.0f);
    a = alpha * 255.0f;
    shape.colours[3] = shape.colours[7] = shape.colours[11] = shape.colours[15] = a;
    right = x + width;
    bottom = y + height;
    x -= width;
    y -= height;
    grow = __builtin_fabsf((f32)(btlFrameCount & 0x1F) - 16.0f);
    tall = grow * 0.25f;
    x -= grow;
    right += grow;
    y -= tall;
    bottom += tall;
    xy = shape.points;
    xy[0] = xy[6] = x;
    xy[1] = xy[3] = y;
    xy[2] = xy[4] = right;
    xy[5] = xy[7] = bottom;
    BtlDrawPolygon2D(&shape, depth, 4, 0x40);
    BtlSortListFree(&shape);
}
