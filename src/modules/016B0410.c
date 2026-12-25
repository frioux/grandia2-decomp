#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001008AC[];
extern u8 D_00108100[];

void func_016B0410(s32 a0) {
    s32 v4;
    s32 v8;
    v8 = M(s32, a0, 0x14);
    (*(s32 (**)(s32))D_001008AC)((v8 + 20));
    v4 = 0;
    while (v4 < 6) {
        (*(s32 (**)(s32))D_001008AC)((s32)((u8 *)&((struct { u8 pad[100]; struct { u8 b[8]; } e[1]; } *)v8)->e[v4]));
        v4 = (v4 + 1);
    }
    (*(s32 (**)(s32))D_00108100)(M(s32, a0, 0x14));
}
