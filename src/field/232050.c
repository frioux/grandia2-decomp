#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S232050_arg0;

void VecSetDbgDraw(S232050_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk0 = fparg0;
    arg0->unk4 = fparg1;
    arg0->unk8 = fparg2;
}

void ColorSetBytesDbgDraw(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    arg0[3] = arg1;
    arg0[2] = arg3;
    arg0[1] = arg2;
    arg0[0] = arg4;
}

void MemZeroDbgDraw(u8 *p, s32 size) {
    s32 n = ((u32) p) & 3;
    u32 *w;
    u32 *end;
    s32 new_var; /* matching quirk */
    s32 words;
    if (n > 0) {
        for (new_var = 0; new_var < n; new_var++) {
            p[new_var] = 0;
        }
    }
    size -= n;
    w = (u32 *) (p + n);
    words = (new_var = size >> 2);
    end = w + words;
    while (w < end) {
        *(w++) = 0;
    }
    n = size;
    n = n & 3;
    if (n > 0) {
        for (new_var = 0; new_var < n; new_var++) {
            p[new_var] = 0;
        }
    }
}
