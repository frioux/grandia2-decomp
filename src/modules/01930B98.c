#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001006C0[];
extern u8 D_00108330[];
extern u8 D_00108334[];
extern s32 func_01930D30();

void func_01930B98(s32 a0) {
    s32 v4;
    v4 = -1;
    if (0.0f < *(f32 *)((*(s32 *)D_00108334) + 20)) {
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)D_00108330))->e[v4].a = 57;
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)D_00108330))->e[v4].a = 55;
    }
    if (0.0f < *(f32 *)((*(s32 *)D_00108334) + 24)) {
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)D_00108330))->e[v4].a = 52;
        v4 = (v4 + 1);
        ((struct { u8 pad[8]; struct { s32 a; } e[1]; } *)(*(s32 *)D_00108330))->e[v4].a = 39;
    }
    if (v4 >= 0) {
        (*(s32 (**)(s32))D_001006C0)(((*(s32 *)D_00108330) + 64));
        *(s32 *)(*(s32 *)D_00108330) = v4;
        M(s32, *(s32 *)D_00108330, 0x4) = func_01930D30;
    }
}
