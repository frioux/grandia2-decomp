#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010812C[];
extern u8 D_00108194[];

void func_01890800(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            v8 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)]);
            M(f32, a0, 0xcc) = (1.0f / ((f32)(M(s16, v8, 0x26))));
            if (!(M(s8, v8, 0x1f))) {
                (*(s32 (**)(s32))D_0010812C)(a0);
            }
            M(s32, a0, 0x54)++;
        case 1:
            (*(s32 (**)(s32))D_00108194)(a0);
            if (M(f32, a0, 0xc8) <= 0.0f) {
                M(f32, a0, 0xc8) = M(f32, a0, 0xcc) = 0.0f;
                M(s32, a0, 0x50)++;
            }
        default:
            break;
        }
    }
}
