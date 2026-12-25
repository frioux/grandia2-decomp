#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108050[];
extern u8 D_00108118[];

void func_01940278(s32 a0) {
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x108) = 0;
            M(f32, a0, 0x10c) = ((*(f32 (**)(s32))D_00108118)(*(s32 *)a0) - M(f32, a0, 0x84));
            M(f32, a0, 0x84) = (M(f32, a0, 0x84) + M(f32, a0, 0x10c));
            M(s32, a0, 0xa4) = 0x8000;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) >= 81) {
                M(f32, a0, 0x84) = (M(f32, a0, 0x84) + M(f32, a0, 0x108));
                M(f32, a0, 0x108) = (M(f32, a0, 0x108) - 1.0f);
                if (M(f32, a0, 0x84) <= M(f32, a0, 0x10c)) {
                    M(s32, a0, 0xa4) = 0;
                    M(s32, a0, 0x84) = 0;
                    (*(s32 (**)(s32, s32))D_00108050)(a0, 64);
                }
            }
            break;
        }
        break;
    }
}
