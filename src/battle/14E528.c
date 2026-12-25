#include "common.h"
#include "battle.h"

typedef struct {
    u32 flags;
    u8 pad4[4];
    f32 x;
    f32 y;
} Arrow14E528;

typedef struct {
    f32 x0, y0, x1, y1;
} Box14E528;

extern s32 D_00161880;
extern void func_00139610(f32 *, f32 *);

/* Draws a bobbing 64-pixel marker at a point of the screen. */
void func_0014E528(Arrow14E528 *arrow) {
    Box14E528 box;
    f32 colour[4];

    (*(void (**)(s32))0x100884)(1);
    (*(void (**)(s32, u32))0x1009F4)(4, 0xFFFFFFFF);
    colour[0] = colour[3] = 0.0f;
    colour[2] = colour[1] = 0.99609375f;
    switch (arrow->flags & 0xFF00) {
    case 0:
        box.x0 = arrow->x;
        box.y0 = arrow->y;
        break;
    case 0x100:
        func_00139610(&box.x0, &box.y0);
        break;
    }
    box.x0 -= 46.0f;
    box.x1 = box.x0 + 64.0f;
    if (arrow->flags & 2) {
        if (arrow->flags & 4) {
            box.y0 += (f32)(~D_00161880 & 0xF);
        }
        box.y1 = box.y0 + 64.0f;
    } else {
        if (arrow->flags & 4) {
            box.y0 -= (f32)(~D_00161880 & 0xF);
        }
        box.y1 = box.y0 - 64.0f;
    }
    (*(void (**)(Box14E528 *, f32))0x100600)(&box, 1.5384615659713745f);
    (*(void (**)(void))0x100880)();
}
