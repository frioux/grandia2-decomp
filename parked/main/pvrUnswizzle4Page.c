/* score 1270: the swizzle loops keep their counters and strides in other registers. */
#include "common.h"

typedef struct  {
    u8 bytes[0x20];
} Row;
extern s32 D_002E80B0[];
extern s32 D_002E81B0[];
extern s32 D_002E8130[];
extern void *memset(void *, s32, u32);
extern s32 pvrUnswizzle4Block();

typedef struct  {
    u8 bytes[0x10];
} Half;

s32 pvrUnswizzle4Page(s32 width, s32 height, u8 *out, u8 *in) {
    u8 done[0x100];
    u8 block[0x100];
    s32 columns = width / 32;
    s32 rows = height / 16;
    s32 y;
    s32 x;
    s32 i;
    s16 temp_new;
    memset(done, 0, 0x100);
    memset(block, 0, 0x100);
    temp_new = y * 0x40;
    for (y = 0; y < rows; y++) {
        s32 pitch = 0x100;
        for (x = 0; x < columns; x++) {
            s32 which = D_002E80B0[(y * columns) + x];
            u8 *src = (in + (D_002E81B0[which] * (pitch << 3))) + (D_002E8130[which] * 0x20);
            for (i = 0; i < 8; i++) {
                *((Row *) (block + (i * 0x20))) = *((Row *) (src + (i * 0x100)));
            }
            pvrUnswizzle4Block(done, columns, columns);
            {
                u8 *dst = out + ((temp_new + x) * 0x10);
                for (i = 0; i < 0x10; i++) {
                    *((Half *) (dst + (i * 0x40))) = *((Half *) (done + (i * 0x10)));
                }
            }
        }
    }
    return 0;
}
