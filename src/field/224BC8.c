#include "common.h"

extern s16 D_0023B1F8;
extern u16 D_0023B1FA;

void func_00224BC8(s16 value) {
    D_0023B1F8 = value;
}

void func_00224BD8(s32 arg0) {
    D_0023B1FA = arg0 & 1;
}

typedef struct {
    f32 x;
    f32 z;
    f32 length;
    f32 angle;
} S224BE8;

extern f32 D_0023B200;
extern f32 D_0023B204;
extern f32 D_0023B208;
extern f32 D_0023B20C;
extern f32 D_0023B210[2];

void func_00224BE8(S224BE8 *in) {
    f32 c;
    f32 s;
    f32 zero;

    if (0.0f < in->x) {
        D_0023B200 = in->x;
    }
    if (0.0f < in->z) {
        D_0023B204 = in->z;
    }
    if (!(D_0023B1FA & 1)) {
        if (0.0f < in->length) {
            D_0023B208 = in->length;
        } else {
            D_0023B208 = D_0023B204;
        }
        if (180.0f <= in->angle) {
            in->angle -= 360.0f;
        }
        if (in->angle < -180.0f) {
            in->angle += 360.0f;
        }
        D_0023B20C = in->angle;
        c = (*(f32 (**)(s32))0x100598)((s32)((-D_0023B20C * 65536.0) / 360.0));
        s = (*(f32 (**)(s32))0x100A44)((s32)((-D_0023B20C * 65536.0) / 360.0));
        zero = 0.0f;
        D_0023B210[0] = D_0023B208 * c - s * zero;
        D_0023B210[1] = D_0023B208 * s + c * zero;
    }
}
