#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100594[];
extern u8 D_0010066C[];
extern u8 D_00100670[];
extern u8 D_00100980[];
extern u8 D_001080E8[];
extern s32 func_01581CA8(s32, s32, s32);
extern s32 func_01581E30(s32, s32, s32);
extern s32 func_01582030(s32, s32, s32);
extern s32 func_01582170(s32, s32, s32);
extern s32 func_01582320(s32, s32, s32);
extern s32 func_01582500(s32, s32, s32);
extern s32 func_01582798(s32, s32, f32);

void func_015816E8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x14);
    v8 = (v4 + 4);
    (*(s32 (**)(void))D_0010066C)();
    (*(s32 (**)(s32))D_00100594)(0);
    if (0.0f < M(f32, v4, 0x360)) {
        func_01581CA8(a0, v4, v8);
    }
    if (0.0f < M(f32, v4, 0x36c)) {
        func_01581E30(a0, v4, v8);
    }
    if (0.0f < M(f32, v4, 0x3f4)) {
        func_01582030(a0, v4, v8);
    }
    if (0.0f < M(f32, v4, 0x3f8)) {
        func_01582170(a0, v4, v8);
    }
    if (M(s32, v4, 0x484) > 0) {
        func_01582320(a0, v4, v8);
    }
    if (M(s32, v4, 0x5c8) > 0) {
        func_01582500(a0, v4, v8);
    }
    if (0.0f < M(f32, v4, 0x400)) {
        func_01582798(v4, v8, M(f32, v4, 0x400));
    }
    v10 = v14 = v18 = v1C = 1.0f;
    (*(s32 (**)(s32))D_00100980)(((u8 *)&v10));
    (*(s32 (**)(s32))D_00100594)(0x100);
    (*(s32 (**)(s32))D_001080E8)(0);
    (*(s32 (**)(void))D_00100670)();
}
