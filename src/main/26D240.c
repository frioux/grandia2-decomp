#include "common.h"

extern s32 __th_get_pkt_screen_idx();
extern s32 thCurrentScreenPacket;

void thScreenPacketUpdate(void) {
    thCurrentScreenPacket = __th_get_pkt_screen_idx();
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

extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern f32 thViewScreenMatrix[];
extern f32 thClipMatrix[];
extern f32 thWindowMatrix[];
extern void thMakeViewMatrices(f32 *, f32 *, f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void vifUnpackBegin(void);
extern void njTransposeMatrix(f32 *);
extern void vifUnpackAddQwords(void *, s32);
extern void vifUnpackEnd(s32);

/* Clamp the view's settings and send its three matrices. */
void thScreenPacketSend(View *v) {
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
    thMakeViewMatrices(thViewScreenMatrix, thClipMatrix, thWindowMatrix, v->zoom, v->x, v->y,
                  njDisplayOffsetX + 2048.0f - 320.0f + v->cx, njDisplayOffsetY + 2048.0f - 240.0f + v->cy,
                  1.0f, 65500.0f, v->fov, v->far);
    vifUnpackBegin();
    njTransposeMatrix(thViewScreenMatrix);
    vifUnpackAddQwords(thViewScreenMatrix, 4);
    njTransposeMatrix(thClipMatrix);
    vifUnpackAddQwords(thClipMatrix, 4);
    njTransposeMatrix(thWindowMatrix);
    vifUnpackAddQwords(thWindowMatrix, 4);
    vifUnpackEnd(0x6C);
}
