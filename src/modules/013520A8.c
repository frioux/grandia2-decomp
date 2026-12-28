#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010190C[];
extern u8 D_00108064[];
extern u8 D_001082F8[];

void func_013520A8(s32 a0) {
    s32 v4;
    f32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x44) < 5) {
        vC = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        v8 = (((((f32)(M(s16, vC, 0x24))) / 5.0f) * ((f32)(M(s32, v4, 0x44)))) + 5e+01f);
    } else {
        v8 = 99999.9f;
    }
    v10 = *(s32 *)D_001082F8;
    vC = 0;
    for (; vC < 12; vC = (vC + 1), v10 = (v10 + 0x254)) {
        if (((struct { u8 pad[112]; struct { f32 a; } e[1]; } *)v4)->e[vC].a < 0.0f) continue;
        if (((struct { u8 pad[112]; struct { f32 a; } e[1]; } *)v4)->e[vC].a < v8) {
            (*(s32 (**)(s32, s32, s32))D_00108064)(a0, v10, ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, v4, 0x3c) - M(f32, v10, 0x80)), (M(f32, v4, 0x40) - M(f32, v10, 0x88))))) * 65536.0) / 6.283184)));
            ((struct { u8 pad[112]; struct { f32 a; } e[1]; } *)v4)->e[vC].a = -1.0f;
        }
    }
}
