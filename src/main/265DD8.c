#include "common.h"

typedef struct {
    f32 r, g, b;
} C;
extern s32 D_008459DC;
extern C D_008459E0[];
extern char D_003FD968[];
extern void func_002A6A80(char *, ...);

C *__th_get_pkt_rgb_pt(f32 r, f32 g, f32 b) {
    s32 i;
    C *c = D_008459E0;

    for (i = 0; i < D_008459DC; i++, c++) {
        if (c->r == r && c->g == g && c->b == b) {
            return c;
        }
    }
    if (D_008459DC >= 0x1E) {
        func_002A6A80(D_003FD968, 0x1E);
        return D_008459E0;
    }
    c = &D_008459E0[D_008459DC++];
    c->r = r;
    c->g = g;
    c->b = b;
    return c;
}
