/* score 180, 4 rows differ: same size, different instructions. */
#include "common.h"

typedef struct {
    s32 a;
    f32 b;
    u32 c;
} S;
extern s32 D_002E6D28;
extern s32 func_002745D8(s32);
extern void __th_PolygonEntry(s32, s32, S *, s32, s32);

void func_002581D8(s32 a, s32 b, s32 c, u32 d, f32 f) {
    s32 t = 0;
    S s;

    if ((s32)d < 0) {
        t = func_002745D8(D_002E6D28);
    }
    s.a = b;
    s.b = f;
    s.c = d;
    __th_PolygonEntry(t, a, &s, c, (d >> 5) & 2);
}
