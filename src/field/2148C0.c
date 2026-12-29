#include "common.h"
#pragma cc 991111-01
#include "slots.h"

typedef struct {
    s32 unk0;
    f32 distance;
    f32 width;
    f32 height;
    u8 pad10[8];
    f32 zoom;
} S239E28;
typedef struct {
    u8 pad0[0x24];
    f32 near;
    f32 far;
} S239DB8;
extern S239E28 D_00239E28;
extern S239DB8 camField;
extern f32 D_002493F8;
extern f32 D_002493FC;
extern f32 D_00249400;
extern f32 D_00249404;
extern f32 D_00249408;
extern f32 D_0024940C;
extern f32 D_00249410;
extern f32 D_00249414;
#define fabsf __builtin_fabsf

void func_002148C0(void) {
    f32 width;
    f32 height;
    f32 zoom;
    f32 angle;
    s32 unused[2];

    width = D_00239E28.width * 0.5f - 15.0f;
    height = D_00239E28.height * 0.5f - 18.0f;
    zoom = D_00239E28.zoom;
    D_002493F8 = **(f32 **) 0x102020;
    D_002493FC = **(f32 **) 0x102024;
    width /= D_002493F8;
    height /= D_002493FC;
    width /= zoom;
    angle = (*(f32 (**)(f32)) atanfSlot)(width);
    height /= zoom;
    D_00249400 = 1.0f / cosf(angle);
    D_00249404 = width;
    D_00249408 = 1.0f / cosf((*(f32 (**)(f32)) atanfSlot)(height));
    D_0024940C = height;
    D_00249414 = fabsf(camField.near);
    D_00249410 = fabsf(camField.far);
}
