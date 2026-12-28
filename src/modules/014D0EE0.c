#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_014D0EE0(s32 a0) {
    s32 v4;
    s32 v8;
    if (M(s32, a0, 0x1c)) {
        if (((((f32)(syRand())) / 32768.0f) < 0.025f)) {
            v4 = (((s32)((((f32)(syRand())) / 32768.0f) * 2e+02f)) + 10);
            v8 = ((s32)((((f32)(syRand())) / 32768.0f) * 255.0f));
            switch (((s32)((((f32)(syRand())) / 32768.0f) * 3.0f))) {
            case 0:
                SePlayEx(0x5b2, v4, v8, 0);
            case 1:
                SePlayEx(0x5b3, v4, v8, 0);
            case 2:
                SePlayEx(0x5b4, v4, v8, 0);
            }
        }
    }
}
