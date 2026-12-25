#include "common.h"

typedef struct {
    f32 volume;
    u8 pad4[0x28];
} Unk164B9C;

typedef struct {
    f32 volume;
    u8 pad4[0x48];
    Unk164B9C channels[16];
} Unk164B50;

extern Unk164B50 D_00164B50;

void func_00121AB0(s32 i, f32 value) {
    if (i >= 0) {
        if (value < 0.0f) {
            value = 0.0f;
        } else if (value > 1.0f) {
            value = 1.0f;
        }
        if (i < 0x10) {
            D_00164B50.channels[i].volume = value;
        } else {
            D_00164B50.volume = value;
        }
    }
}
