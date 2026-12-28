/* score 410 - 1 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} S222538Vert;
typedef struct  {
    s32 active;
    f32 level;
    f32 z;
    s32 rgb;
} S222538;
extern S222538Vert *D_0023A3D4;
extern s32 D_0023B174;

void func_00222538(S222538 *fade) {
    S222538Vert *v;
    f32 z;
    s32 color;
    if (fade->active == 0) {
        return;
    }
    v = D_0023A3D4;
    D_0023B174 = fade->level * 255.0f;
    if (D_0023B174 == 0) {
        return;
    }
    if (D_0023B174 >= 0x100) {
        D_0023B174 = 0xFF;
    }
    z = 1.0f / fade->z;
    color = (D_0023B174 << 24) | fade->rgb;
    v[3].y = 480.0f;
    v[3].x = 640.0f;
    v[3].color = color;
    v[3].z = z;
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = z;
    v[0].color = color;
    do {
    }
    while (0);
    v[1].x = 0.0f;
    v[1].y = 480.0f;
    do {
        v[1].z = z;
    }
    while (0);
    v[1].color = color;
    v[2].x = 640.0f;
    v[2].y = 0.0f;
    v[2].z = z;
    v[2].color = color;
    if (D_0023B174 == 0xFF) {
        (*((void (**)(S222538Vert *, s32, s32)) 0x1005E4))(v, 4, 0);
    } else {
        (*((void (**)(s32, s32)) 0x100588))(0, 8);
        (*((void (**)(s32, s32)) 0x100588))(1, 6);
        (*((void (**)(S222538Vert *, s32, s32)) 0x1005E4))(v, 4, 1);
    }
}
