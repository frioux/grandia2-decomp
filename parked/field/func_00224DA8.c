/* score 120 - the function pointer load sits before the divide */
#include "common.h"

typedef struct  {
    f32 x;
    f32 z;
} S23B210;
extern u16 D_0023B1FA;
extern S23B210 D_0023B210;
extern f32 D_0023B208;
extern f32 D_0023B20C;

void func_00224DA8(S23B210 *in) {
    f32 x;
    f32 z;
    f32 length;
    f32 angle;
    if (D_0023B1FA & 1) {
        x = in->x;
        z = -in->z;
        D_0023B210.x = x;
        D_0023B210.z = z;
        length = (*((f32 (**)(f32)) 0x100A4C))((x * x) + (z * z));
        if (length != 0.0f) {
//{
            angle = x / length;
            angle = (*((f32 (**)(f32)) 0x101904))(angle);
//|
            angle = ((f32 (*)(f32)) (*(s32 *) 0x101904))(x / length);
//|
            angle = x / length;
            angle = ((f32 (*)(f32)) (*(s32 *) 0x101904))(angle);
//|
            angle = x / length;
            angle = ((f32 (*)(f32)) (*(volatile s32 *) 0x101904))(angle);
//|
            angle = (*((f32 (* volatile *)(f32)) 0x101904))(x / length);
//}
            angle = (((s32) ((angle * 65536.0) / 6.283184)) * 360.0) / 65536.0;
            if (0.0f <= z) {
                angle = -angle;
            }
        } else {
            angle = D_0023B208;
        }
        D_0023B208 = length;
        D_0023B20C = angle;
    }
}
