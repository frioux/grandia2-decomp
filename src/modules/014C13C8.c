#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_00108338[];

s32 func_014C13C8(s32 a0, s32 a1) {
    s32 v8;
    s32 padC;
    s32 v10[12];
    s32 v40;
    if (M(s32, a1, 0x30) == *(s32 *)(*(s32 *)D_00108338)) {
        v8 = M(s32, M(s32, a0, 0x18), 0x58);
    } else {
        v40 = 0;
        v8 = 0;
        while (v8 < 12) {
            if (((struct { u8 p[48]; u32 m:32; } *)a1)->m & (1 << v8)) {
                v10[v40++] = v8;
            }
            v8 = (v8 + 1);
        }
        v8 = v10[((s32)(((f32)v40) * (((f32)(*(s32 (**)(void))D_00101970)()) / 32768.0f)))];
    }
    M(s32, a1, 0x30) = ((M(s32, a1, 0x30)) ^ (1 << v8));
    return v8;
}
