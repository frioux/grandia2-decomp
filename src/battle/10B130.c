#include "common.h"

typedef struct {
    void *items;
    void *keys;
    void *order;
} List0010B130;

void func_0010B130(List0010B130 *list) {
    (*(void (**)(void *))0x101798)(list->items);
    (*(void (**)(void *))0x101798)(list->keys);
    (*(void (**)(void *))0x101798)(list->order);
    NO_TAIL_CALL();
}

extern f32 func_0010AF00(f32);

/* A colour from a hue in degrees-like units, a saturation and a value. */
typedef union {
    u32 value;
    struct {
        u32 b : 8;
        u32 g : 8;
        u32 r : 8;
        u32 a : 8;
    } part;
} Colour0010B188;

u32 func_0010B188(s32 hue, f32 saturation, f32 value) {
    Colour0010B188 colour;
    f32 angle;
    f32 part;
    f32 p;
    f32 q;
    f32 t;
    s32 sector;

    if (saturation < 0.0f) {
        saturation = 0.0f;
    }
    if (saturation > 1.0f) {
        saturation = 1.0f;
    }
    if (value < 0.0f) {
        value = 0.0f;
    }
    if (value > 1.0f) {
        value = 1.0f;
    }
    hue &= 0xFFFF;
    angle = hue / 10922.667f;
    part = (*(f32 (**)(f32))0x100678)(angle);
    sector = (s32)(*(f32 (**)(f32))0x10193C)(angle);
    p = value * (1.0f - saturation);
    q = value * (1.0f - saturation * part);
    t = value * (1.0f - saturation * (1.0f - part));
    switch (sector) {
    case 0:
        colour.part.r = (s32)(value * 255.0f);
        colour.part.g = (s32)(t * 255.0f);
        colour.part.b = (s32)(p * 255.0f);
        break;
    case 1:
        colour.part.r = (s32)(q * 255.0f);
        colour.part.g = (s32)(value * 255.0f);
        colour.part.b = (s32)(p * 255.0f);
        break;
    case 2:
        colour.part.r = (s32)(p * 255.0f);
        colour.part.g = (s32)(value * 255.0f);
        colour.part.b = (s32)(t * 255.0f);
        break;
    case 3:
        colour.part.r = (s32)(p * 255.0f);
        colour.part.g = (s32)(q * 255.0f);
        colour.part.b = (s32)(value * 255.0f);
        break;
    case 4:
        colour.part.r = (s32)(t * 255.0f);
        colour.part.g = (s32)(p * 255.0f);
        colour.part.b = (s32)(value * 255.0f);
        break;
    case 5:
        colour.part.r = (s32)(value * 255.0f);
        colour.part.g = (s32)(p * 255.0f);
        colour.part.b = (s32)(q * 255.0f);
        break;
    }
    colour.part.a = 0xFF;
    return colour.value;
}
