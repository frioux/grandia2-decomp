#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00108050[];
extern u8 D_00108070[];
extern u8 D_001082F8[];

void func_01934BA8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((*(s32 *)D_001082F8) + 0x950);
    v8 = M(s32, v4, 0x11c);
    if (M(s32, v4, 0x48) >= 64) {
        (*(s32 (**)(s32, s32, f32, s32))D_00108070)(v4, M(s32, a0, 0xa8), 0.0f, 0);
        if (M(s32, a0, 0x48) == 69) {
            (*(s32 (**)(s32, s32))D_00108050)(v4, 69);
        }
        M(f32, v4, 0x68) = M(f32, a0, 0x68);
    }
    if (M(s32, a0, 0x48) >= 64) {
        (*(s32 (**)(s32, s32))D_00108050)(a0, 126);
    } else {
        M(s32, a0, 0x74) = 5;
    }
    if (!((M(s32, a0, 0x74) < 5) || (*(s32 *)v8 != *(s32 *)a0))) {
        if (*(s32 *)a0 != 4) {
            M(s32, v4, 0xdc) = M(s32, v8, 0x4);
            M(s32, v4, 0xe0) = M(s32, v8, 0x8);
            M(Block12, v4, 140) = M(Block12, v4, 128);
        }
        *(s32 *)v8 = 0;
    }
}
