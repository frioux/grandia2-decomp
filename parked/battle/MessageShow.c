#include "common.h"

typedef struct {
    f32 width;
    f32 height;
    f32 x;
    f32 y;
    f32 scale;
    f32 unk14;
    u32 colors[5];
} MessageBox;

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
    MessageBox box;
} Message;

extern Message *gMessage;
extern s32 TextWidth(u8 *text, s32 length);
extern void *func_0010F410(s32 size);

void MessageShow(u8 *text, s32 length, s32 frames) {
    Message *message = gMessage;
    u8 *out;
    MessageBox *box;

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
//{
    box->height = 32.0f;
    box->colors[0] = 0;
    box->colors[1] = 0xE0000020;
    box->colors[2] = 0xE0000020;
    box->unk14 = -1.15f;
    box->scale = 0;
    box->colors[3] = 0xA04020A0;
    box->colors[4] = 0xA04020A0;
//|
    box->height = 32.0f;
    box->unk14 = -1.15f;
    box->scale = 0;
    box->colors[0] = 0;
    box->colors[1] = box->colors[2] = 0xE0000020;
    box->colors[3] = box->colors[4] = 0xA04020A0;
//|
    box->height = 32.0f;
    box->unk14 = -1.15f;
    box->colors[0] = box->scale = 0;
    box->colors[2] = box->colors[1] = 0xE0000020;
    box->colors[4] = box->colors[3] = 0xA04020A0;
//|
    box->scale = box->colors[0] = 0;
    box->height = 32.0f;
    box->unk14 = -1.15f;
    box->colors[1] = box->colors[2] = 0xE0000020;
    box->colors[3] = box->colors[4] = 0xA04020A0;
//|
    box->height = 32.0f;
    box->unk14 = -1.15f;
    box->scale = 0;
    box->colors[1] = box->colors[2] = 0xE0000020;
    box->colors[0] = 0;
    box->colors[3] = box->colors[4] = 0xA04020A0;
//}
}
