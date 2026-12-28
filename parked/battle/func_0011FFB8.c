/* Parked: score 695. The kind is copied to a2 and the faded colour is built in other registers. */
#include "common.h"

typedef struct {
    f32 x, y, z;
    f32 size;                   /* +0xC */
    u8 pad10[0xC];
    u32 color;                  /* +0x1C */
    u8 pad20[4];
} Bit0011FFB8;

typedef struct {
    s32 kind;
    s32 unk4;
    s32 time;                   /* +0x8 */
    s32 unkC;
    Bit0011FFB8 *bits;          /* +0x10 */
} Spark0011FFB8;

typedef struct {
    f32 width;
    f32 height;
    u32 color;
    s32 flags;
    s32 unk10[4];
} Sprite0011FFB8;

extern u8 D_00161AC0[];
extern u8 D_001676F0[];
extern void func_001191E8(Sprite0011FFB8 *, void *, f32, f32, f32, f32);

/* Draws the sparks of one effect slot, fading out after 64 frames. */
void func_0011FFB8(Spark0011FFB8 *spark) {
    Sprite0011FFB8 sprite;
    Bit0011FFB8 *bit;
    s32 color;
    s32 count;
    s32 kind;

    ((s32 (*)(s32, s32)) *(s32 *)0x100588)(0, 8);
    ((void (*)(s32, s32)) *(s32 *)0x100588)(1, 10);
    ((void (*)(void *)) *(s32 *)0x100A14)(D_00161AC0);
    ((void (*)(s32)) *(s32 *)0x100884)(1);
    color = -0x5F90;
    if (spark->kind >= 5) {
        color = 0xFF70FFA0;
        if (spark->kind <= 6) {
            color = 0xFF70A0FF;
        }
    }
    kind = spark->kind;
    if (spark->time >= 64) {
        color = (color & 0xFFFFFF) | ((s32)((128 - spark->time) * 255 * 0.015625f) << 24);
    }
    if (kind == 2 || kind == 5 || kind == 7) {
        ((void (*)(s32, u32)) *(s32 *)0x1009F4)(0x17, color);
    } else {
        ((void (*)(s32, u32)) *(s32 *)0x1009F4)(0x18, color);
    }
    sprite.flags = 4;
    count = 12;
    if (spark->kind == 2) {
        count = 16;
    }
    for (bit = spark->bits; count > 0; count--, bit++) {
        sprite.width = sprite.height = bit->size;
        sprite.color = bit->color;
        func_001191E8(&sprite, D_001676F0, bit->x, bit->y, bit->z, 0.29411763f);
    }
    ((void (*)(void)) *(s32 *)0x100880)();
}
