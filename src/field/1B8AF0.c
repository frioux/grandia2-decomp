#include "common.h"

typedef struct {
    u8 unk0[0x14];
    f32 x;
    f32 y;
} Sprite;

extern Sprite *D_002378B8;

void func_001B8AF0(void) {
    D_002378B8->x -= 1.0f;
    D_002378B8->y -= 1.0f;
    (*(void (**)(Sprite *))0x100608)(D_002378B8);
}
