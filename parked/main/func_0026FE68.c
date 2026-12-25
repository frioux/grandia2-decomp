/* permuter best, score 6200 (it may carry permuter constructs). */
#include "common.h"

typedef struct  {
    u8 b[16];
} Row16;
typedef struct  {
    u8 b[32];
} Row32;
extern u32 D_002E7F30[];
extern u32 D_002E7FB0[];
extern u32 D_002E8030[];
extern void *memset(void *, s32, u32);
extern void func_0026FC50(u8 *, u8 *);

inline void readBlock(u8 *block, u8 *src, s32 x, s32 y, s32 pitch);
inline void writeBlock(u8 *block, u8 *dst, u32 cell, s32 pitch);

s32 func_0026FE68(s32 width, s32 height, u8 *src, u8 *dst) {
    u8 in[0x100];
    u8 out[0x100];
    s32 columns = width / 32;
    s32 rows = height / 16;
    s32 x;
    s32 y;
    u32 cell;
    u8 (*new_var)[0x100];
    memset(in, 0, 0x100);
    new_var = &in;
    memset(out, 0, 0x100);
    for (y = 0; y < rows; y++) {
        for (x = 0; x < columns; x++) {
            cell = D_002E7F30[(y * columns) + x];
            readBlock(*new_var, src, x, (short) y, 0x40);
            func_0026FC50(in, out);
            writeBlock(out, dst, cell, 0x100);
        }
    }
    return 0;
}
