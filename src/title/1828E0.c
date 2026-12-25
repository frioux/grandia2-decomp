#include "common.h"

typedef struct {
    u8 unk0[0x14];
    f32 x;
    f32 y;
} Sprite;

extern Sprite *D_0018C7D8;

void func_001828E0(void) {
    D_0018C7D8->x -= 1.0f;
    D_0018C7D8->y -= 1.0f;
    (*(void (**)(Sprite *))0x100608)(D_0018C7D8);
}
