#include "common.h"

struct _reent {
    s32 pad[3];
    void *errors;
};
extern struct _reent *_impure_ptr;
extern char D_003FE1C8[];

void func_0029A2A8(void *, const char *, ...);
void *memset(void *, int, u32);
void *memcpy(void *, const void *, u32);
s32 func_0026FE68(s32, s32, u8 *, u8 *);

/* the inverse of func_00270580: put the blocks of a texture back in order */
s32 func_00270290(s32 width, s32 height, u8 *src, u8 *dst) {
    u8 page[0x2000];
    u8 work[0x2000];
    s32 ny;
    s32 lines;
    s32 rows;
    s32 pitchOut;
    s32 pitchIn;
    s32 nx;
    s32 x;
    s32 i;
    u8 *p;
    u8 *q;
    s32 last;
    s32 y;
    for (y = 0; y < 11; y++) {
        if (width == (0x400 >> y)) {
            break;
        }
    }
    if (y == 11) {
        goto bad;
    }
    memset(page, 0, 0x2000);
    memset(work, 0, 0x2000);
    for (y = 0; y < 11; y++) {
        if (height == (0x400 >> y)) {
            break;
        }
    }
    if (y == 11) {
        bad:
        func_0029A2A8(_impure_ptr->errors, D_003FE1C8);
        return -1;
    }
    nx = ((width - 1) / 128) + 1;
    last = ((height - 1) / 128) + 1;
    ny = last;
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
            p = (src + ((pitchOut * y) * (nx << 7))) + (pitchOut * x);
            q = page;
            for (i = 0; i < lines; i++) {
                memcpy(q, p, pitchOut);
                q += 0x40;
                p += pitchOut * nx;
            }
            func_0026FE68(0x80, 0x80, page, work);
            p = (dst + ((pitchIn * y) * (nx << 5))) + (pitchIn * x);
            q = work;
            for (i = 0; i < rows; i++) {
                memcpy(p, q, pitchIn);
                p += pitchIn * nx;
                q += 0x100;
            }
        }
    }
    return 0;
}
