#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_001080FC[];
extern u8 D_00108140[];
extern u8 D_00108160[];
extern u8 D_00108190[];
extern u8 D_00108224[];
extern u8 D_001082F8[];
extern s32 func_019D6ED0(s32);
extern s32 func_019D7148(s32);
extern s32 func_019D7920();
extern s32 func_019D7C90(s32, s32, s32);
extern s32 func_019D7D68(s32);
extern s32 func_019D8220();

void func_019D7228(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(*(s32 (**)(s32))D_00108160)(a0)) return;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(6, 64, a0, 0);
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(80);
            v4 = M(s32, a0, 0x118);
            v10 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)]);
            M(s32, v4, 0x48) = M(s16, v10, 0x18);
            if (M(s32, v4, 0x48) >= 5) {
                M(s32, v4, 0x48) = 4;
            }
            M(s32, v4, 0x4c) = M(s32, v4, 0x48);
            v10 = 0;
            while (v10 < 4) {
                ((struct { u8 pad[20]; struct { s32 a; u8 p[8]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            M(s32, v4, 0x44) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            func_019D6ED0(a0);
            if (!(M(s32, v4, 0x44))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            (*(s32 (**)(s32, s32))D_00108140)(0x164, 0);
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x104) = func_019D7920;
            }
            break;
        case 2:
            if (M(s32, v4, 0x48) > 0) {
                if (!((M(s32, a0, 0x4c)) & 31)) {
                    v14 = ((*(s32 *)D_001082F8) + 0xba4);
                    v10 = 0;
                    while (v10 < 4) {
                        if (!((M(s32, v14, 0x48) != 1) || ((struct { u8 pad[20]; struct { s32 a; u8 p[8]; } e[1]; } *)v4)->e[v10].a)) break;
                        v10 = (v10 + 1);
                        v14 = (v14 + 0x254);
                    }
                    if (v10 < 4) {
                        func_019D7C90(a0, v10, *(s32 *)v14);
                    }
                    M(s32, v4, 0x48)--;
                    if (M(s32, v4, 0x4c) == 1) {
                        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, v14, func_019D8220);
                    }
                }
            } else {
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            v14 = 0;
            while (v14 < 4) {
                if (((struct { u8 pad[20]; struct { s32 a; u8 p[8]; } e[1]; } *)v4)->e[v14].a) break;
                v14 = (v14 + 1);
            }
            if (v14 >= 4) {
                M(s32, a0, 0x104) = 0;
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            (*(s32 (**)(s32))D_00108224)(a0);
            func_019D7148(a0);
        }
        return;
    }
    func_019D7D68(a0);
}
