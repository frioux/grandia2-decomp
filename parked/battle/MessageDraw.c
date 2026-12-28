/* Parked: score 10. Draws the message box; the two copies of the box pointer are made in the other order. */
#include "common.h"

typedef struct  {
    f32 width;
    f32 height;
    f32 x;
    f32 y;
    f32 scale;
    f32 unk14;
    u32 colors[5];
} MessageBox;
typedef struct  {
    s32 state;
    s32 wait;
    s32 length;
    s32 width;
    s32 frames;
    s32 unk14[3];
    s32 texlist[1];
    s32 hasTexture;
    u8 text[0x2C];
    MessageBox box;
} Message;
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
extern Message *gMessage;
extern s32 D_170418;
extern void func_0013D898(MessageBox *box);

void MessageDraw(void) {
    Message *message = gMessage;
    MessageBox *box;
    MessageBox *frame;
    Quad quad;
    if (((message == 0) || (message->state < 0x10)) || (message->state >= 0x20)) {
        return;
    }
    frame = &message->box;
    do {
    } while (0);
    box = &message->box;
    func_0013D898(box);
    if (message->state < 0x12) {
        return;
    }
    if (message->length < 0x15) {
        ((void (*)(void *)) (*((s32 *) 0x100A14)))(&D_170418);
    } else {
        ((void (*)(void *)) (*((s32 *) 0x100A14)))(message->texlist);
    }
    ((void (*)(s32)) (*((s32 *) 0x100884)))(1);
    ((void (*)(s32, u32)) (*((s32 *) 0x1009F4)))(0, (((s32) (frame->scale * 255.0f)) << 24) | 0xFFFFFF);
    quad.u0 = 0;
    quad.v0 = 0;
    if (message->length < 0x15) {
        quad.u1 = message->width * 0.00390625f;
    } else {
        quad.u1 = message->width * 0.001953125f;
    }
    quad.v1 = 0.75f;
    quad.x0 = box->x + 8.0f;
    quad.x1 = quad.x0 + message->width;
    quad.y0 = box->y + 4.0f;
    quad.y1 = quad.y0 + 24.0f;
    ((void (*)(Quad *, f32)) (*((s32 *) 0x100600)))(&quad, 0.952381f);
    ((void (*)(void)) (*((s32 *) 0x100880)))();
}
