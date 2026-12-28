/* score 125: the disc fills the delay slot of the last loop's entry test from the epilogue. */
#include "common.h"

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 color;
} Corner;

typedef struct {
    u8 pad0[0x18];
    u32 image[1];
} Sheet;

extern u32 func_00273CF8(u32 *);
extern u32 func_00273D48(u32 *);

/* Pull a polygon's outermost texture coordinates half a texel inwards. */
void func_0026A798(Sheet *sheet, Corner *corners, s32 count) {
    f32 umin, umax, vmin, vmax;
    f32 du, dv;
    f32 width;
    f32 height;
    s32 i;

    if (sheet != 0) {
        umin = 1.0f;
        vmin = 1.0f;
        umax = 0.0f;
        vmax = 0.0f;
        for (i = 0; i < count; i++) {
            if (corners[i].u < umin) {
                umin = corners[i].u;
            } else if (umax < corners[i].u) {
                umax = corners[i].u;
            }
            if (corners[i].v < vmin) {
                vmin = corners[i].v;
            } else if (vmax < corners[i].v) {
                vmax = corners[i].v;
            }
        }
        width = func_00273CF8(sheet->image);
        height = func_00273D48(sheet->image);
        du = 0.5f / width;
        dv = 0.5f / height;
        for (i = 0; i < count; i++) {
            if (corners[i].u == umin) {
                corners[i].u += du;
            } else if (corners[i].u == umax) {
                corners[i].u -= du;
            }
            if (corners[i].v == vmin) {
                corners[i].v += dv;
            } else if (corners[i].v == vmax) {
                corners[i].v -= dv;
            }
        }
    }
}
