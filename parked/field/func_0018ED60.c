/* parked (score 420): the order of the stores into the four vertices */
#include "common.h"
#include "slots.h"

/* a white-out style quad over the whole 640x480 screen */
void func_0018ED60(void) {
    f32 v[4][4];

    v[0][0] = 0.0f;
    v[0][1] = 0.0f;
    v[0][2] = 0.1f;
    v[0][3] = 0.0f;
    v[1][0] = 0.0f;
    v[1][1] = 480.0f;
    v[1][2] = 0.1f;
    v[1][3] = 0.0f;
    v[2][0] = 640.0f;
    v[2][1] = 0.0f;
    v[2][2] = 0.1f;
    v[2][3] = 0.0f;
    v[3][0] = 640.0f;
    v[3][1] = 480.0f;
    v[3][2] = 0.1f;
    v[3][3] = 0.0f;
    (*(void (**)(f32 *, s32, s32))njDrawPolygonSlot)(v[0], 4, 0);
}
