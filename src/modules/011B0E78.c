#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108050[];
extern u8 D_00108190[];
extern u8 D_0010821C[];
extern u8 D_0010833C[];

void func_011B0E78(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 1;
            M(s32, a0, 0x28) = M(s32, v4, 0x38);
            M(s32, a0, 0x2c) = M(s32, v4, 0x4c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x60);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) >= 8) {
                M(s32, a0, 0x54)++;
                M(f32, a0, 0x98) = M(f32, a0, 0x9c) = M(f32, a0, 0xa0) = 0.0f;
                M(s32, a0, 0x4c) = -1;
            }
            break;
        case 2:
        case 3:
            if (M(s32, a0, 0x54) == 2) {
                if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 2, 0)) {
                    M(s32, a0, 0x3c) = 0;
                    M(s32, a0, 0x4c) = 0;
                    M(s32, a0, 0x54)++;
                }
            } else if (68.0f <= (((f32)(M(s32, a0, 0x4c))) + (M(f32, a0, 0x44) * 2.0f))) {
                if ((M(s32, a0, 0x1c0)) & 6) {
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                } else {
                    (*(s32 (**)(s32, s32))D_00108050)(a0, 64);
                }
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x108) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (*(s32 *)(*(s32 *)D_0010833C) == 12) {
                if (0.0f <= M(f32, a0, 0x108)) {
                    if (68.0f <= M(f32, a0, 0x108)) {
                        (*(s32 (**)(s32))D_0010821C)(*(s32 *)a0);
                        M(f32, a0, 0x108) = -1.0f;
                    }
                    M(f32, a0, 0x108) = (M(f32, a0, 0x108) + 1.0f);
                }
                M(s32, a0, 0x218)--;
                if (M(s32, a0, 0x218) <= 0) {
                    M(s32, a0, 0x1c0) = ((M(s32, a0, 0x1c0)) & (-7));
                }
            }
            if (!((M(s32, a0, 0x1c0)) & 6)) {
                (*(s32 (**)(s32, s32))D_00108050)(a0, 64);
            }
            break;
        }
        break;
    }
}
