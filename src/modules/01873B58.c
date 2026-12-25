#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00108050[];
extern u8 D_001082F8[];

void func_01873B58(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x11c);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[*(s32 *)v4]);
    (*(s32 (**)(s32, s32))D_00108050)(v8, 128);
    if (*(s32 *)v8 != 4) {
        (*(s32 (**)(s32, s32))D_00108050)(a0, M(s32, v4, 0x4));
        M(s32, a0, 0x50) = M(s32, v4, 0x8);
        M(Block12, a0, 140) = M(Block12, a0, 128);
    }
    *(s32 *)v4 = 0;
}
