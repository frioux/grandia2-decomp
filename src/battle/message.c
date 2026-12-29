/* The one-line message box over the fight. */
#include "common.h"
#include "btl_caption.h"
#include "slots.h"
#include "btl_actor.h"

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

extern u8 gMessageTexName[];
extern s32 TextWidth(u8 *text, s32 length);
extern void *BattleAlloc(s32 size);
extern void TextRender(u8 *, s32, s32);
extern void BattleFree(void *);
extern void WindowDraw(Panel *);

void MessageInit(void) {
    u8 param[0x30];
    s32 *image;
    CaptionTexList *list;
    gMessage = 0;
    image = ((s32 *(*)(s32)) *(s32 *)memAllocSlot)(0x4000);
    *image = 0;
    ((void (*)(void *, s32 *, s32, s32, s32)) *(s32 *)njSetTextureInfoSlot)(param, image, 0x8902, 0x100, 0x20);
    list = &gMessageTextures;
    list->count = 1;
    list->names = (CaptionTexName *)gMessageTexName;
    ((void (*)(void *, void *, s32, s32)) *(s32 *)njSetTextureNameSlot)(list->names, param, 0xFD, 0x40800000);
    ((void (*)(void *)) *(s32 *)njLoadTextureSlot)(list);
    ((void (*)(s32 *)) *(s32 *)memFreeSlot)(image);
}

void MessageExit(void) {
    (*(s32 (**)(CaptionTexList *))njReleaseTextureSlot)(&gMessageTextures);
}

void MessageShow(u8 *text, s32 length, s32 frames) {
    Message *message = gMessage;
    u8 *out;
    Panel *box;

    if (message == 0) {
        gMessage = BattleAlloc(0x80);
        message = gMessage;
        message->list.count = 0;
    }
    message->frames = frames;
    message->state = 0;
    message->length = length;
    message->width = TextWidth(text, length);
    out = message->text;
    while (length > 0) {
        *out++ = *text++;
        length--;
    }
    box = &message->box;
    message->box.width = (f32)message->width + 16.0f;
    box->height = 32.0f;
    box->z = -1.15f;
    box->alpha = 0.0f;
    box->kind = 0;
    box->top[0].color = box->top[1].color = 0xE0000020;
    box->bottom[0].color = box->bottom[1].color = 0xA04020A0;
}

void MessageClose(void) {
    if (gMessage != 0) {
        gMessage->state = 0x20;
    }
}

void MessageUpdate(void) {
    Message *message = gMessage;
    Panel *box;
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
            box->alpha = 0.0f;
            message->state++;
            message->wait = 0;
        case 1:
            if ((++message->wait) >= 4) {
            if (message->length < 0x15) {
                ((void (*)(void *)) (*(s32 *)njSetTextureSlot))(&gMessageTextures);
                TextRender(message->text, 0, message->length | 0x100);
            } else {
                if (message->list.count == 0) {
                    clear = ((u32 *(*)(s32)) (*(s32 *)memAllocSlot))(0x8000);
                    *clear = 0;
                    ((void (*)(u32 *, u32 *, s32, s32, s32)) (*(s32 *)njSetTextureInfoSlot))(image, clear, 0x8902, 0x200, 0x20);
                    message->list.count = 1;
                    message->list.names = &message->texture;
                    ((void (*)(u8 *, u32 *, s32, s32)) (*(s32 *)njSetTextureNameSlot))(&message->texture, image, 0xFE, 0x40800000);
                    ((s32 (*)(CaptionTexList *)) (*(s32 *)njLoadTextureSlot))(&message->list);
                    ((void (*)(u32 *)) (*(s32 *)memFreeSlot))(clear);
                }
                ((void (*)(CaptionTexList *)) (*(s32 *)njSetTextureSlot))(&message->list);
                TextRender(message->text, 0, message->length | 0x300);
            }
            message->state = 0x10;
        }
            break;
        case 0x10:
            box->y = 350.0f;
            box->width = 16.0f;
            message->state++;
            box->alpha = 0.0f;
            box->x = (320.0f - (message->width * 0.5f)) - 8.0f;
        case 0x11:
            box->alpha += 0.125f;
            if (box->alpha >= 1.0f) {
            box->alpha = 1.0f;
            message->state++;
        }
            width = message->width * ((f32 (*)(s32)) (*(s32 *)njSinSlot))((s32) (box->alpha * 16384.0f));
            box->width = width + 16.0f;
            box->x = (320.0f - (width * 0.5f)) - 8.0f;
            break;
        case 0x20:
            box->alpha = 0.0f;
            message->state++;
            message->wait = 0;
        case 0x21:
            if ((++message->wait) >= 4) {
            if (message->list.count != 0) {
                ((void (*)(CaptionTexList *)) (*(s32 *)njReleaseTextureSlot))(&message->list);
            }
            BattleFree(gMessage);
            gMessage = 0;
        }
            break;
    }
}

/* Draws the message box, then its text once the box has opened. */
void MessageDraw(void) {
    Message *message = gMessage;
    Panel *box;
    Quad quad;
    if (((message == 0) || ((s32)message->state < 0x10)) || ((s32)message->state >= 0x20)) {
        return;
    }
    box = &message->box;
    WindowDraw(box);
    if ((s32)message->state < 0x12) {
        return;
    }
    if (message->length < 0x15) {
        ((void (*)(void *)) (*(s32 *)njSetTextureSlot))(&gMessageTextures);
    } else {
        ((void (*)(void *)) (*(s32 *)njSetTextureSlot))(&message->list);
    }
    ((void (*)(s32)) (*(s32 *)njQuadTextureStartSlot))(1);
    ((void (*)(s32, u32)) (*(s32 *)njSetQuadTextureSlot))(0, (((s32) (box->alpha * 255.0f)) << 24) | 0xFFFFFF);
    quad.u0 = 0;
    box = &message->box;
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
    ((void (*)(Quad *, f32)) (*(s32 *)njDrawQuadTextureSlot))(&quad, 0.952381f);
    ((void (*)(void)) (*(s32 *)njQuadTextureEndSlot))();
}
