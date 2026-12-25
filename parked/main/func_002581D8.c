/* 60: the store of d happens before the argument setup. */
#include "common.h"

typedef struct {
    s32 a;
    f32 b;
    u32 c;
} S;
extern s32 D_002E6D28;
extern s32 func_002745D8(s32);
extern void __th_PolygonEntry(s32, void *, S *, void *, u64);

void func_002581D8(void *a, s32 b, void *c, s32 d, f32 f) {
    s32 t = 0;
    S s;

    if (d < 0) {
        t = func_002745D8(D_002E6D28);
    }
    s.a = b;
    s.b = f;
    s.c = d;
    __th_PolygonEntry(t, a, &s, c, (d & 0x40) >> 5);
}
