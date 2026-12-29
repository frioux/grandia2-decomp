#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01691B30(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (((((f32)(syRand())) / 32768.0f) <= 0.25f)) {
        vC = (a1 + 0x75c);
        v8 = (a1 + 0x15c);
        while (((u32)v8 < vC)) {
            if (!(*(s32 *)v8)) {
                (*(s32 *)v8)++;
                M(s32, v8, 0x4) = 0;
                M(s32, v8, 0x8) = 0;
                M(s32, v8, 0xc) = 0;
                M(s32, v8, 0x10) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
                M(s32, v8, 0x14) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
                break;
            }
            v8 = (v8 + 24);
        }
    }
}
