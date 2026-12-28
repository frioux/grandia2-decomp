/* score 1332 - 4 instructions more than the disc, so the shape of the code differs */
#include "common.h"

typedef struct  {
    s32 unk0;
    f32 distance;
    f32 width;
    f32 height;
    u8 pad10[8];
    f32 unk18;
} S239E28;
typedef struct  {
    u8 pad0[0x24];
    f32 near;
    f32 far;
} S239DB8;
extern S239E28 D_00239E28;
extern volatile S239DB8 D_00239DB8;
extern f32 D_002493F8;
extern f32 D_002493FC;
extern f32 D_00249400;
extern f32 D_00249404;
extern f32 D_00249408;
extern f32 D_0024940C;
extern f32 D_00249410;
extern f32 D_00249414;

void func_002148C0(void) {
    f32 width;
    f32 height;
    f32 cosine;
    s32 temp_new;
    width = (D_00239E28.width * 0.5f) - 15.0f;
    D_002493F8 = *(*((f32 **) 0x102020));
    height = (D_00239E28.height * 0.5f) - 18.0f;
    width /= D_002493F8;
    D_002493FC = *(*((f32 **) 0x102024));
    height /= D_002493FC;
    temp_new = D_00239E28.unk18;
    width /= temp_new;
    height /= temp_new;
    cosine = (*((f32 (**)()) 0x10192C))((*((f32 (**)(f32)) 0x101910))(width), temp_new);
    D_00249404 = width;
    D_00249400 = 1.0f / cosine;
    cosine = (*((f32 (**)(f32)) 0x10192C))((*((f32 (**)()) 0x101910))());
    D_0024940C = height;
    D_00249408 = 1.0f / cosine;
    D_00249410 = __builtin_fabsf(D_00239DB8.far);
    D_00249414 = __builtin_fabsf(D_00239DB8.near);
}
