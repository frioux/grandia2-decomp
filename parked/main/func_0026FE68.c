/* structure right; register allocation differs (the texture block swizzle). */
#include "common.h"

typedef struct {
    u8 b[16];
} Row16;

typedef struct {
    u8 b[32];
} Row32;

extern u32 D_002E7F30[];
extern u32 D_002E7FB0[];
extern u32 D_002E8030[];
extern void *memset(void *, s32, u32);
extern void func_0026FC50(u8 *, u8 *);

/* copy the 16 x 16 block at (x, y) of a picture `pitch` bytes wide */
static __inline__ void readBlock(u8 *block, u8 *src, s32 x, s32 y, s32 pitch) {
    s32 i;
    u8 *from = src + y * (pitch * 16) + x * 16;

    for (i = 0; i < 16; i++) {
        ((Row16 *)block)[i] = *(Row16 *)(from + i * pitch);
    }
}

/* put the converted block at cell's place in pages `pitch` bytes wide */
static __inline__ void writeBlock(u8 *block, u8 *dst, u32 cell, s32 pitch) {
    s32 i;
    u8 *to = dst + D_002E8030[cell] * (pitch * 8) + D_002E7FB0[cell] * 0x20;

    for (i = 0; i < 8; i++) {
        *(Row32 *)(to + i * pitch) = ((Row32 *)block)[i];
    }
}

s32 func_0026FE68(s32 width, s32 height, u8 *src, u8 *dst) {
    u8 in[0x100];
    u8 out[0x100];
    s32 columns = width / 32;
    s32 rows = height / 16;
    s32 x, y;
    u32 cell;

    memset(in, 0, 0x100);
    memset(out, 0, 0x100);
    for (y = 0; y < rows; y++) {
        for (x = 0; x < columns; x++) {
            cell = D_002E7F30[y * columns + x];
            readBlock(in, src, x, y, 0x40);
            func_0026FC50(in, out);
            writeBlock(out, dst, cell, 0x100);
        }
    }
    return 0;
}
