#include "common.h"

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} __attribute__((aligned(4))) Color00108818;

extern s32 D_0016189C;
extern s32 D_001618A0[];
extern Color00108818 D_00161AA0;
extern f32 D_00161AA4;
extern f32 D_00161AA8;
extern f32 D_00165C80;
extern f32 D_00165720;
extern f32 func_00125A78(void);

void func_00108818(void) {
    Color00108818 color;
    f32 scale;
    f32 x;
    s32 *buffer;

    if (D_0016189C != 0) {
        if (D_0016189C == 2) {
            scale = D_00165C80;
            color.a = 0xFF;
            color.b = D_00161AA0.b * scale;
            color.g = D_00161AA0.g * scale;
            color.r = D_00161AA0.r * scale;
            (*(void (**)(Color00108818))0x1009A4)(color);
        } else {
            (*(void (**)(Color00108818))0x1009A4)(D_00161AA0);
            if (D_0016189C == 3) {
                buffer = D_001618A0;
                x = D_00161AA4 * func_00125A78();
                scale = func_00125A78();
                (*(void (**)(s32 *, f32, f32))0x100694)(buffer, x, D_00161AA8 - D_00165720 + D_00165720 * scale);
            }
        }
        (*(void (**)(s32 *))0x1009AC)(D_001618A0);
        D_0016189C = 0;
    }
}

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
    buffer = ((s32 *(*)(s32)) *(s32 *)0x1017A8)((width * height) * 2);
    *buffer = 0;
    ((void (*)(void *, s32 *, s32, s32, s32)) *(s32 *)0x100A18)(&image, buffer, 0x902, width, height);
    texture->image = data;
    texture->unk4 = 1;
    ((void (*)(s32, void *, s32, s32)) *(s32 *)0x100A20)(data, &image, id + 0x110, 0x40800000);
    ((s32 (*)(Texture00108998 *)) *(s32 *)0x10077C)(texture);
    ((void (*)(s32 *)) *(s32 *)0x101798)(buffer);
    NO_TAIL_CALL();
}
