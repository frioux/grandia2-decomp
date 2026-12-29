#include "common.h"
#include "btl_panel.h"

typedef struct {
    s32 state;
    s32 wait;
    s32 length;
    s32 width;
    s32 frames;
    s32 unk14[3];
    s32 *texlist;
    s32 hasTexture;
    u8 text[0x2C];
    Panel box;
} Message;

extern Message *gMessage;
extern s32 TextWidth(u8 *text, s32 length);
extern void *func_0010F410(s32 size);

void MessageShow(u8 *text, s32 length, s32 frames) {
    Message *message = gMessage;
    u8 *out;
    Panel *box;

    if (message == 0) {
        gMessage = func_0010F410(0x80);
        message = gMessage;
        message->hasTexture = 0;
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
