/* score 140 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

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
extern S222538Vert *gFieldWorkBuffer;
extern s32 D_0023B174;

void ScreenFadeDraw(S222538 *fade) {
    int new_var3;
    unsigned int new_var2;
    S222538Vert *v;
    f32 z;
    void (**new_var)(s32, s32);
    s32 color;
    if (fade->active == 0) {
        return;
    }
    v = gFieldWorkBuffer;
    new_var2 = 3;
    D_0023B174 = fade->level * 255.0f;
    if (D_0023B174 == 0) {
        return;
    }
    color = 0x100;
    if (D_0023B174 >= color) {
        D_0023B174 = 0xFF;
    }
    z = 1.0f / fade->z;
    new_var3 = 0xFF;
    color = fade->rgb | (D_0023B174 << 24);
    v[new_var2].y = 480.0f;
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
    v[2].color = color;
    v[2].z = z;
    if (((unsigned char) D_0023B174) == new_var3) {
        (*((void (**)(S222538Vert *, s32, s32)) njDrawPolygonSlot))(v, 4, 0);
    } else {
        new_var = (void (**)(s32, s32)) njColorBlendingModeSlot;
        (*new_var)(0, 8);
        (*new_var)(1, 6);
        (*((void (**)(S222538Vert *, s32, s32)) njDrawPolygonSlot))(v, 4, 1);
    }
}
