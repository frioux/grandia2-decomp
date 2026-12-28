#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108064[];
extern u8 D_00108140[];
extern s32 func_014C13C8(s32, s32);
extern s32 func_014C1540(s32, s32);

void func_014C10E8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    vC = 0;
    v8 = (a1 + 88);
    while (vC < 12) {
        switch (M(s32, v8, 0x4)) {
        case 0:
            break;
        case 1:
            M(s32, v8, 0x8)++;
            M(s32, v8, 0xc) = ((M(s32, v8, 0xc)) - 25);
            M(s32, v8, 0x10) = ((M(s32, v8, 0x10)) - 8);
            M(s32, v8, 0x14) = ((M(s32, v8, 0x14)) - 12);
            M(s32, v8, 0x18) = ((M(s32, v8, 0x18)) - 4);
            if (!((M(s32, a1, 0x4) || !(M(s32, a1, 0x30))) || (M(s32, v8, 0x8) != M(s32, v8, 0x1c)))) {
                (*(s32 (**)(s32, s32))D_00108140)(0x5aa, ((*(s32 *)v8) + 128));
                (((struct { u8 pad[92]; struct { s32 a; u8 p[28]; } e[1]; } *)a1)->e[func_014C13C8(a0, a1)].a)++;
            }
            if (M(s32, v8, 0x8) == 76) {
                (*(s32 (**)(s32, s32, s32))D_00108064)(M(s32, a0, 0x18), *(s32 *)v8, M(s32, *(s32 *)v8, 0xa8));
            }
            if (M(s32, v8, 0x8) == 112) {
                M(s32, a1, 0x44)--;
                if (M(s32, a1, 0x4) == 1) {
                    ((struct { u8 pad[0x250]; struct { s32 a; u8 p[136]; } e[1]; } *)a1)->e[vC].a++;
                }
                M(s32, v8, 0x4) = 0;
            }
            break;
        }
        vC = (vC + 1);
        v8 = (v8 + 32);
    }
    func_014C1540(a0, a1);
}
