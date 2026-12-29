#include "common.h"

void *memset(void *, int, u32);
void *memcpy(void *, const void *, u32);
s32 pvrUnswizzle4Page(s32, s32, u8 *, u8 *);

/* reorder the blocks of a texture, a 128x128 page at a time */
s32 pvrUnswizzle4(s32 width, s32 height, u8 *dst, u8 *src) {
    u8 page[0x2000];
    u8 work[0x2000];
    s32 ny;
    s32 lines;
    s32 rows;
    s32 pitchOut;
    s32 pitchIn;
    s32 nx;
    s32 x;
    s32 y;
    s32 i;
    u8 *p;
    u8 *q;
    memset(page, 0, 0x2000);
    memset(work, 0, 0x2000);
    nx = ((width - 1) / 128) + 1;
    ny = ((height - 1) / 128) + 1;
    if (nx == 1) {
        pitchOut = width / 2;
        rows = width / 4;
    } else {
        pitchOut = 0x40;
        rows = 0x20;
    }
    if (ny == 1) {
        lines = height;
        pitchIn = height << 1;
    } else {
        pitchIn = 0x100;
        lines = 0x80;
    }
    for (y = 0; y < ny; y++) {
        for (x = 0; x < nx; x++) {
            p = (src + ((pitchIn * y) * (nx << 5))) + (pitchIn * x);
            q = work;
            for (i = 0; i < rows; i++) {
                memcpy(q, p, pitchIn);
                q += 0x100;
                p += pitchIn * nx;
            }
            pvrUnswizzle4Page(0x80, 0x80, page, work);
            p = (dst + ((pitchOut * y) * (nx << 7))) + (pitchOut * x);
            q = page;
            for (i = 0; i < lines; i++) {
                memcpy(p, q, pitchOut);
                p += pitchOut * nx;
                q += 0x40;
            }
        }
    }
    return 0;
}
