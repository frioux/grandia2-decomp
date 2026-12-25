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
