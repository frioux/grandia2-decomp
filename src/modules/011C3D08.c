#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100588[];
extern u8 D_00100594[];
extern u8 D_0010066C[];
extern u8 D_00100670[];
extern u8 D_00100980[];
extern u8 D_001080E8[];
extern s32 func_011C3E20(s32, s32);
extern s32 func_011C4488(s32, s32);
extern s32 func_011C4910(s32, s32);

void func_011C3D08(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x118);
    (*(s32 (**)(void))D_0010066C)();
    func_011C3E20(a0, v4);
    func_011C4488(a0, v4);
    func_011C4910(a0, v4);
    (*(s32 (**)(s32, s32))D_00100588)(0, 8);
    (*(s32 (**)(s32, s32))D_00100588)(1, 6);
    v10 = v14 = v18 = v1C = 1.0f;
    (*(s32 (**)(s32))D_00100980)(((u8 *)&v10));
    (*(s32 (**)(s32))D_00100594)(0x100);
    (*(s32 (**)(s32))D_001080E8)(0);
    (*(s32 (**)(void))D_00100670)();
}
