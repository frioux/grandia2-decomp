/* Parked: score 910. Where a light aimed at an object points; prologue order and saved registers differ. */
#include "common.h"

typedef struct  {
    u16 type;
    s16 words;
    u16 unk4;
    s16 count;
} Chunk0012A910;
typedef struct  {
    s32 unk0;
    u32 **model;
    f32 x;
    f32 y;
    f32 z;
} Object0012A910;
typedef struct  {
    s32 yaw;
    s32 spread;
    s32 pitch;
} Light0012A910;

void func_0012A910(Object0012A910 *object, Light0012A910 *light) {
    f32 direction[4];
    u8 *chunk;
    u8 *point;
    s32 header;
    s32 facing;
    s32 delta;
    s32 low;
    s32 high;
    s32 n;
    f32 top;
    u8 temp_new;
    do {
    }
    while (0);
    facing = 0;
    if (!(((f32 (*)(f32)) (*((s32 *) 0x100A4C)))((object->x * object->x) + (object->z * object->z)) < 1.0f)) {
        facing = (s32) ((((f32 (*)(f32, f32)) (*((s32 *) 0x10190C)))(object->x, object->z) * 65536.0) / 6.283184);
    }
    low = 0x10000;
    top = 0.0f;
    chunk = (u8 *) (*object->model);
    high = 0;
    if (chunk != 0) {
        for (header = *((u32 *) chunk); (header & 0xFFFF) != 0xFF; header = *((u32 *) chunk)) {
            switch (header & 0xFFFF) {
                case 0x29:
                case 0x2A:
                    n = ((Chunk0012A910 *) chunk)->count;
                    point = chunk + 8;
                    for (; n > 0; n--) {
                    delta = (s32) ((((f32 (*)(f32, f32)) (*((s32 *) 0x10190C)))(((f32 *) point)[0] + object->x, ((f32 *) point)[2] + object->z) * 65536.0) / 6.283184);
                    if (((f32 *) point)[1] > top) {
                        top = ((f32 *) point)[1];
                    }
                    header = *((u32 *) chunk);
                    do {
                    }
                    while (0);
                    delta = (delta - facing) & 0xFFFF;
                    point += 0x18;
                    if (((Chunk0012A910 *) chunk)->type == 0x2A) {
                        point += 4;
                    }
                    if (delta > 0x8000) {
                        if (delta < low) {
                            low = delta;
                        }
                    } else
                        if (high < delta) {
                        high = delta;
                    }
                }
                    break;
            }
            chunk += ((((s32) header) >> 16) << 2) + 4;
        }
    }
    light->yaw = ((facing + low) - 0x1000) & 0xFFFF;
    temp_new = ((high - low) & 0xFFFF) + 0x2000;
    light->spread = temp_new;
    direction[0] = object->x;
    direction[1] = (object->y + top) + 300.0f;
    direction[2] = object->z;
    ((void (*)()) (*((s32 *) 0x100AA4)))(direction, chunk);
    light->pitch = (s32) ((((f32 (*)(f32)) (*((s32 *) 0x101904)))(direction[1]) * 65536.0) / 6.283184);
}
