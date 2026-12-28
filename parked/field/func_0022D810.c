/* score 5 - near miss, one register operand differs */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} S23B528Vert;
extern S23B528Vert D_0023B528[];
extern s16 D_00249826;
extern s32 func_002361E0(f32);

void func_0022D810(void) {
    S23B528Vert *v;
    f32 t;
    f32 x;
    s32 alpha;
    s32 color;
    s32 max;
    float new_var;
    if (D_00249826 < 31) {
        t = D_00249826;
        new_var = 319.0f - (t * 10.0f);
        v = D_0023B528;
        x = new_var;
        v[2].x = x;
        v[3].x = x;
        alpha = func_002361E0(__builtin_fabsf(t * 10.0f) * 0.8f);
        if (((u32) alpha) >= 0x100) {
            alpha = 0xFF;
        }
        color = 0x7FFFFFFF;
        color -= alpha << 8;
        color -= alpha << 16;
        v[2].color = color;
        v[3].color = color;
        x = (v[23].x = t);
        x = 319.0f - (x * (new_var = -10.0f));
        v[22].x = x;
        alpha = func_002361E0(__builtin_fabsf(t * new_var) * 0.8f);
        if (((u32) alpha) >= 0x100) {
            alpha = 0xFF;
        }
        color = 0x7FFFFFFF;
        color -= alpha;
        color -= alpha << 8;
        v[22].color = color;
        v[23].color = color;
        ((void (*)(S23B528Vert *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 1);
        ((void (*)(S23B528Vert *, s32, s32)) (*((s32 *) 0x1005E4)))(&v[20], 4, 1);
    }
}
