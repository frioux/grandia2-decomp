#include "common.h"

extern s32 __th_get_pkt_screen_idx();
extern s32 D_00845C68;

void func_0026D240(void) {
    D_00845C68 = __th_get_pkt_screen_idx();
}

typedef struct {
    f32 x;
    f32 y;
    f32 fov;
    f32 far;
    f32 zoom;
    f32 cx;
    f32 cy;
} View;

extern s32 D_002E7184;
extern s32 D_002E7188;
extern f32 D_002E7668[];
extern f32 D_002E76A8[];
extern f32 D_002E76E8[];
extern void func_0026CB20(f32 *, f32 *, f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_002605A0(void);
extern void njTransposeMatrix(f32 *);
extern void func_002605C8(void *, s32);
extern void func_00260828(s32);

/* Clamp the view's settings and send its three matrices. */
void func_0026D268(View *v) {
    if (v->fov == 2.0f) {
        v->fov = 350.0f;
    }
    if ((v->fov == 1.0f && v->far == 60000.0f) || (v->fov == 5.0f && v->far == 45000.0f)) {
        v->far = 45000.0f;
        v->fov = 5.0f;
    } else if (v->zoom < 900.0f && v->zoom > 200.0f) {
        if (v->fov <= 100.0f) {
            v->fov = 20.0f;
        }
    } else if (v->fov > 400.0f) {
        v->fov = 400.0f;
    }
    func_0026CB20(D_002E7668, D_002E76A8, D_002E76E8, v->zoom, v->x, v->y,
                  D_002E7184 + 2048.0f - 320.0f + v->cx, D_002E7188 + 2048.0f - 240.0f + v->cy,
                  1.0f, 65500.0f, v->fov, v->far);
    func_002605A0();
    njTransposeMatrix(D_002E7668);
    func_002605C8(D_002E7668, 4);
    njTransposeMatrix(D_002E76A8);
    func_002605C8(D_002E76A8, 4);
    njTransposeMatrix(D_002E76E8);
    func_002605C8(D_002E76E8, 4);
    func_00260828(0x6C);
}
