#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001006C0[];
extern u8 D_001082F8[];
extern u8 D_00108330[];
extern u8 D_00108334[];
extern s32 func_019A0DB8();

void func_019A0BE8(s32 a0) {
    s32 v4;
    v4 = -1;
    if (!(!(0.0f < *(f32 *)((*(s32 *)D_00108334) + 20)) || (M(s32, ((*(s32 *)D_001082F8) + 0xba4), 0x48) < 64))) {
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)D_00108330))->e[v4].a = 204;
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)D_00108330))->e[v4].a = 199;
    }
    if (!(!(0.0f < *(f32 *)((*(s32 *)D_00108334) + 24)) || (M(s32, ((*(s32 *)D_001082F8) + 0xdf8), 0x48) < 64))) {
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)D_00108330))->e[v4].a = 198;
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)D_00108330))->e[v4].a = 193;
    }
    if (v4 >= 0) {
        (*(s32 (**)(s32))D_001006C0)(((*(s32 *)D_00108330) + 64));
        *(s32 *)(*(s32 *)D_00108330) = v4;
        M(s32, *(s32 *)D_00108330, 0x4) = func_019A0DB8;
    }
}
