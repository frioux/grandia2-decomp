#include "common.h"

typedef struct {
    u8 data[0x30];
} Image00108998;

typedef struct {
    s32 image;
    s32 unk4;
} Texture00108998;

void func_00108998(s32 data, Texture00108998 *texture, s32 width, s32 height, s32 id) {
    Image00108998 image;
    s32 *buffer;

    buffer = (*(s32 *(**)(s32))0x1017A8)(width * height * 2);
    *buffer = 0;
    (*(void (**)(void *, s32 *, s32, s32, s32))0x100A18)(&image, buffer, 0x902, width, height);
    texture->image = data;
    texture->unk4 = 1;
    (*(void (**)(s32, void *, s32, s32))0x100A20)(data, &image, id + 0x110, 0x40800000);
    (*(s32 (**)(Texture00108998 *))0x10077C)(texture);
    (*(void (**)(s32 *))0x101798)(buffer);
    NO_TAIL_CALL();
}
