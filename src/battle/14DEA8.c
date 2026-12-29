#include "common.h"
#include "slots.h"
#pragma oldas

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Quad;
typedef struct {
    f32 width;
    f32 unk4;
    f32 x;
    f32 y;
    f32 alpha;
} Box;
typedef struct {
    u8 unk0[0xC];
    s32 column;
    s32 line;
    u8 unk14[0x10];
    s32 state;
    f32 x;
    f32 y;
    s32 cursor;
    u8 unk34[0x40];
    u8 pane[8];
    Box box;
    u8 unk90[0x18];
    s32 focus;
    u8 unkAC[0x2C];
    s32 flags;
} Tutorial;
extern Tutorial *gTutorial;
extern u8 *btlMenuTextures;
extern s32 btlFrameCount;
extern void TutorialSpotlightDraw(s32 *);
extern void TutorialArrowDraw(s32 *);
extern void WindowDraw(Box *);

#define ASPECT (100.0f / 65.0f)
#define DrawQuad(quad) ((void (*)(Quad *, f32)) * (s32 *)njDrawQuadTextureSlot)(quad, ASPECT)
#define SetTexture(i, color) ((void (*)(s32, u32)) * (s32 *)njSetQuadTextureSlot)(i, color)
#define SetPane(pane) ((s32 (*)(u8 *)) * (s32 *)njSetTextureSlot)(pane)

/* Draws the tutorial's window, its three lines of text and the cursor. */
void TutorialDraw(void) {
    Tutorial *tutorial = gTutorial;
    Quad quad;
    Box *box;
    u32 color;
    f32 swing;

    if (tutorial == NULL) {
        return;
    }
    SetPane(tutorial->pane);
    if (tutorial->focus != 0) {
        TutorialSpotlightDraw(&tutorial->focus);
    }
    if (tutorial->flags & 1) {
        TutorialArrowDraw(&tutorial->flags);
    }
    if (tutorial->state == 0) {
        return;
    }
    tutorial->box.x = tutorial->x + ((640.0f - tutorial->box.width) * 0.5f - 60.0f);
    tutorial->box.y = tutorial->y;
    box = &tutorial->box;
    WindowDraw(box);
    if (tutorial->state == 2) {
        return;
    }
    SetPane(tutorial->pane);
    ((void (*)(s32)) * (s32 *)njQuadTextureStartSlot)(1);
    color = ((s32)(box->alpha * 255.0f) << 24) | 0xFFFFFF;
    SetTexture(0, color);
    quad.u0 = 0.0f;
    quad.v0 = 0.0f;
    quad.u1 = 0.984375f;
    quad.v1 = 0.75f;
    quad.x0 = box->x + 8.0f;
    quad.x1 = quad.x0 + 504.0f;
    quad.y0 = box->y + 4.0f;
    quad.y1 = quad.y0 + 24.0f;
    DrawQuad(&quad);
    SetTexture(1, color);
    quad.y0 += 26.0f;
    quad.y1 = quad.y0 + 24.0f;
    DrawQuad(&quad);
    SetTexture(2, color);
    quad.y0 += 26.0f;
    quad.y1 = quad.y0 + 24.0f;
    DrawQuad(&quad);
    if (tutorial->cursor != 0) {
        SetPane(btlMenuTextures);
        SetTexture(1, color);
        if (tutorial->cursor == 1) {
            quad.u0 = 0.2109375f;
            quad.v0 = 0.8203125f;
            quad.u1 = 0.33203125f;
            quad.v1 = 0.94140625f;
        } else {
            quad.u0 = 0.2109375f;
            quad.v0 = 0.8203125f;
            quad.u1 = 0.33203125f;
            quad.v1 = 0.94140625f;
        }
        swing = njSin(btlFrameCount * 0x600) * 16.0f;
        quad.x0 = box->x + tutorial->column + 8.0f + 16.0f - swing;
        quad.y0 = box->y + tutorial->line * 26.0f + 4.0f;
        quad.x1 = quad.x0 + 2.0f * swing;
        quad.y1 = quad.y0 + 32.0f;
        DrawQuad(&quad);
    }
    ((void (*)(void)) * (s32 *)njQuadTextureEndSlot)();
}
