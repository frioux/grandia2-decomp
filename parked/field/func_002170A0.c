/* score 140 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    u8 pad0[0x34];
    u16 flags;
    u8 alpha;
} S2170A0;

void func_002170A0(S2170A0 *obj) {
    f32 color[4];
    f32 a;
    int new_var;
    f32 new_var2;
    if (obj->alpha == 0xFF) {
        (*((void (**)(s32)) 0x100594))((*(*((s32 **) 0x102034))) & (~0x830));
    } else {
        new_var = obj->alpha;
        a = new_var / 255.0f;
        new_var = 0x810;
        ;
        if (new_var = (*obj).flags & 1) {
            new_var2 = a;
            color[0] = new_var2;
            color[1] = 0.0f;
            color[2] = 0.0f;
            color[3] = 0.0f;
        } else {
            new_var = 0x820;
            color[0] = a - 1.0f;
            color[1] = 0.0f;
            color[2] = 0.0f;
            color[3] = 0.0f;
        }
        if (!obj) {
        }
        (*((void (**)(s32)) 0x100594))((*(*((s32 **) 0x102034))) | new_var);
        (*((void (**)(u32, s32)) 0x10097C))(0xFFFFFFFF, 0x800);
        (*((void (**)(f32 *)) 0x100980))(color);
    }
}
