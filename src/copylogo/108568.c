#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    s32 unk8;
    f32 scaleX;
    f32 scaleY;
    s32 unk14;
    void *texture;
    void *rect;
} Sprite;

extern Sprite D_00108950;
extern u8 D_00108900[];
extern u8 D_00108908[];

void func_00108568(s8 unused) {
    Sprite *sprite = &D_00108950;

    sprite->x = 0.0f;
    sprite->y = 0.0f;
    sprite->scaleX = 1.0f;
    sprite->scaleY = 1.0f;
    sprite->unk14 = 0;
    sprite->texture = D_00108900;
    sprite->rect = D_00108908;
    (*(void (**)(Sprite *, f32, s32, s32))njDrawSprite2DSlot)(sprite, -1500.0f, 0, 0x21);
}
