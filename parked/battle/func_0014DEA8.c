#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))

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

extern Tutorial *D_00170900;
extern u8 *D_00161AD4;
extern s32 D_00161880;
extern void func_0014E238(s32 *);
extern void func_0014E528(s32 *);
extern void func_0013D898(Box *);

#define SetTexture SLOT(void (*)(s32, u32), 0x1009F4)
#define Draw SLOT(void (*)(Quad *, f32), 0x100600)

void func_0014DEA8(void) {
    Tutorial *tutorial = D_00170900;
    Quad quad;
    Box *box;
    u32 color;
    f32 swing;

    if (tutorial == 0) {
        return;
    }
    SLOT(void (*)(u8 *), 0x100A14)(tutorial->pane);
    if (tutorial->focus != 0) {
        func_0014E238(&tutorial->focus);
    }
    if (tutorial->flags & 1) {
        func_0014E528(&tutorial->flags);
    }
    box = &tutorial->box;
    if (tutorial->state == 0) {
        return;
    }
    box->x = tutorial->x + ((640.0f - box->width) * 0.5f - 60.0f);
    box->y = tutorial->y;
    func_0013D898(box);
    if (tutorial->state == 2) {
        return;
    }
    SLOT(void (*)(u8 *), 0x100A14)(tutorial->pane);
    SLOT(void (*)(s32), 0x100884)(1);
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
    Draw(&quad, 100.0f / 65.0f);
    SetTexture(1, color);
    quad.y0 += 26.0f;
    quad.y1 = quad.y0 + 24.0f;
    Draw(&quad, 100.0f / 65.0f);
    SetTexture(2, color);
    quad.y0 += 26.0f;
    quad.y1 = quad.y0 + 24.0f;
    Draw(&quad, 100.0f / 65.0f);
    if (tutorial->cursor != 0) {
        SLOT(void (*)(u8 *), 0x100A14)(D_00161AD4);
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
        swing = SLOT(f32 (*)(s32), 0x100A44)(D_00161880 * 0x600) * 16.0f;
        quad.x0 = box->x + tutorial->column + 8.0f + 16.0f - swing;
        quad.x1 = quad.x0 + 2.0f * swing;
        quad.y0 = box->y + tutorial->line * 26.0f + 4.0f;
        quad.y1 = quad.y0 + 32.0f;
        Draw(&quad, 100.0f / 65.0f);
    }
    SLOT(void (*)(void), 0x100880)();
}
