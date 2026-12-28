/* Parked: m2c draft made to compile. */
#include "common.h"

typedef struct  {
    f32 width;
    f32 height;
    f32 x;
    f32 y;
    f32 scale;
} MessageBox;
typedef struct  {
    u32 state;
    s32 wait;
    s32 length;
    s32 width;
    s32 frames;
    u8 glyphs[0xC];
    u32 *texlist;
    s32 hasTexture;
    u8 text[0x2C];
    MessageBox box;
} Message;
extern Message *gMessage;
extern u8 D_170418[];
extern void TextRender(u8 *, s32, s32);
extern void BattleFree(void *);

void MessageUpdate(void) {
    Message *message = gMessage;
    MessageBox *box;
    u32 image[12];
    u32 *clear;
    f32 width;
    if (message == 0) {
        return;
    }
    if (message->frames > 0) {
        if ((--message->frames) <= 0) {
            message->state = 0x20;
        }
    }
    box = &message->box;
    switch (message->state) {
        case 0:
            box->scale = 0.0f;
            message->state++;
            message->wait = 0;
        case 1:
            if ((++message->wait) >= 4) {
            if (message->length < 0x15) {
                ((void (*)(u8 *)) (*((s32 *) 0x100A14)))(D_170418);
                TextRender(message->text, 0, message->length | 0x100);
            } else {
                if (message->hasTexture == 0) {
                    clear = ((u32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x8000);
                    *clear = 0;
                    ((void (*)(u32 *, u32 *, s32, s32, s32)) (*((s32 *) 0x100A18)))(image, clear, 0x8902, 0x200, 0x20);
                    message->hasTexture = 1;
                    message->texlist = (u32 *) message->glyphs;
                    ((void (*)(u8 *, u32 *, s32, s32)) (*((s32 *) 0x100A20)))(message->glyphs, image, 0xFE, 0x40800000);
                    ((s32 (*)(u32 **)) (*((s32 *) 0x10077C)))(&message->texlist);
                    ((void (*)(u32 *)) (*((s32 *) 0x101798)))(clear);
                }
                ((void (*)(u32 **)) (*((s32 *) 0x100A14)))(&message->texlist);
                TextRender(message->text, 0, message->length | 0x300);
            }
            message->state = 0x10;
        }
            break;
        case 0x10:
            box->y = 350.0f;
            box->width = 16.0f;
            message->state++;
            box->scale = 0.0f;
            box->x = (320.0f - (message->width * 0.5f)) - 8.0f;
        case 0x11:
            box->scale += 0.125f;
            if (box->scale >= 1.0f) {
            box->scale = 1.0f;
            message->state++;
        }
            width = message->width * ((f32 (*)(s32)) (*((s32 *) 0x100A44)))((s32) (box->scale * 16384.0f));
            box->width = width + 16.0f;
            box->x = (320.0f - (width * 0.5f)) - 8.0f;
            break;
        case 0x20:
            box->scale = 0.0f;
            message->state++;
            message->wait = 0;
        case 0x21:
            if ((++message->wait) >= 4) {
            if (message->hasTexture != 0) {
                ((void (*)(u32 **)) (*((s32 *) 0x1008AC)))(&message->texlist);
            }
            BattleFree(gMessage);
            gMessage = 0;
        }
            break;
    }
}
