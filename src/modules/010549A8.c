#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00108050[];
extern u8 D_0010819C[];

void func_010549A8(s32 a0) {
    s32 v4;
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (*(s32 *)a0 < 4) {
                v4 = M(s32, a0, 0x120);
                M(s32, a0, 0x28) = M(s32, v4, 0x5c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x94);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            } else {
                v4 = M(s32, a0, 0x120);
                M(s32, a0, 0x28) = M(s32, v4, 0x38);
                M(s32, a0, 0x2c) = M(s32, v4, 0x4c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x60);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(f32, a0, 0x38) = (*(f32 (**)(s32, s32, s32))D_0010819C)(a0, 2, 0);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x3c) = 0;
            M(f32, a0, 0xb8) = 0.1f;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) < 128) {
            } else if (M(s32, a0, 0x4c) < 160) {
                M(f32, a0, 0xb8) = (0.55f - ((*(f32 (**)(s32))D_00100598)(((s32)((((f32)(M(s32, a0, 0x4c))) - 128.0f) * 1024.0f))) * 0.45f));
            } else {
                M(f32, a0, 0xb8) = 1.0f;
                (*(s32 (**)(s32, s32))D_00108050)(a0, 64);
            }
            break;
        }
        break;
    }
}
