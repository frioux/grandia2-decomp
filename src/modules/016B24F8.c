#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108140[];

void func_016B24F8(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 vC;
    switch (M(s32, a0, 0x78)) {
    case 0:
        M(s32, a0, 0x90) = 0;
        v4 = a0;
        M(s32, v4, 0x18) = 0;
        v4 = (v4 + 28);
        M(s32, v4, 0x18) = 0;
        v4 = (v4 + 28);
        M(s32, v4, 0x18) = 0;
        v4 = (v4 + 28);
        M(s32, v4, 0x18) = 0;
        M(s32, a0, 0x74) = 0;
        M(s32, a0, 0x78)++;
    case 1:
        if (M(s32, a0, 0x74) < 31) {
            vC = (((((M(s32, a0, 0x74)) * (M(s32, a0, 0x74))) * 255) / 0x384) * 0x1010101);
        }
        if (M(s32, a0, 0x74) < 31) {
            v4 = a0;
            M(s32, v4, 0x14) = vC;
            v4 = (v4 + 28);
            M(s32, v4, 0x14) = vC;
            v4 = (v4 + 28);
            M(s32, v4, 0x14) = vC;
            v4 = (v4 + 28);
            M(s32, v4, 0x14) = vC;
            break;
        } else {
            M(s32, a0, 0x74) = 0;
            M(s32, a0, 0x78)++;
            if ((((M(s32, a0, 0x80)) & 2) && !((M(s32, a0, 0x80)) & 1))) {
                M(s32, (a0 + 0xfffffcb8), 0x70) = 11;
                (*(s32 (**)(s32, s32))D_00108140)(0x682, 0);
            }
        }
    case 2:
        break;
    }
}
