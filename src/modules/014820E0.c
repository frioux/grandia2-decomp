#include "common.h"
#include "btl_slots.h"

extern u8 D_014846F8[];
extern u8 D_01484708[];

void func_014820E0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = 0;
    while (v4 < 4) {
        if (((((f32)(syRand())) / 32768.0f) <= *(f32 *)((v4 * 4) + D_014846F8))) {
            v8 = 0;
            while (v8 < 64) {
                vC = (s32)((u8 *)&((struct { u8 pad[56]; struct { u8 b[100]; } e[1]; } *)a0)->e[((s32)((((f32)(syRand())) / 32768.0f) * 64.0f))]);
                if (*(s32 *)vC >= 20) {
                    SePlayHeld(*(s32 *)((v4 * 4) + D_01484708), (vC + 48));
                    break;
                }
                v8 = (v8 + 1);
            }
        }
        v4 = (v4 + 1);
    }
}
