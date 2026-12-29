#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 size;
    u8 pad10[0xC];
    u32 color;
    u8 pad20[4];
} Bit0011FFB8;
typedef struct {
    s32 kind;
    s32 unk4;
    s32 time;
    s32 unkC;
    Bit0011FFB8 *bits;
} Spark0011FFB8;
typedef struct {
    f32 width;
    f32 height;
    u32 color;
    s32 flags;
    s32 unk10[4];
} Sprite0011FFB8;
extern u8 btlFxTexList[];
extern u8 btlSparkBitSprite[];
extern void BtlSpriteDraw3d(Sprite0011FFB8 *, void *, f32, f32, f32, f32);

void FxHitSparksSlotDraw(Spark0011FFB8 *spark) {
    Sprite0011FFB8 sprite;
    Bit0011FFB8 *bit;
    s32 color;
    s32 count;
    s32 kind;
    ((s32 (*)(s32, s32))*(s32 *)njColorBlendingModeSlot)(0, 8);
    ((void (*)(s32, s32))*(s32 *)njColorBlendingModeSlot)(1, 10);
    ((void (*)(void *))*(s32 *)njSetTextureSlot)(btlFxTexList);
    ((void (*)(s32))*(s32 *)njQuadTextureStartSlot)(1);
    color = -0x5F90;
    if (spark->kind >= 5) {
        color = 0xFF70FFA0;
        if (spark->kind <= 6) {
            color = 0xFF70A0FF;
        }
    }
    do { } while (0); /* matching quirk */
    kind = spark->kind;
    if (spark->time >= 64) {
        color &= 0xFFFFFF;
        color |= (s32)((128 - spark->time) * 255 * 0.015625f) << 24;
    }
    if (((kind == 2) || (kind == 5)) || (kind == 7)) {
        ((void (*)(s32, u32))*(s32 *)njSetQuadTextureSlot)(0x17, color);
    } else {
        ((void (*)(s32, u32))*(s32 *)njSetQuadTextureSlot)(0x18, color);
    }
    sprite.flags = 4;
    count = 12;
    if (spark->kind == 2) {
        count = 16;
    }
    for (bit = spark->bits; count > 0; count--, bit++) {
        sprite.width = (sprite.height = bit->size);
        sprite.color = bit->color;
        BtlSpriteDraw3d(&sprite, btlSparkBitSprite, bit->x, bit->y, bit->z, 0.29411763f);
    }
    ((void (*)(void))*(s32 *)njQuadTextureEndSlot)();
}
