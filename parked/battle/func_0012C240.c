#include "common.h"

typedef struct {
    f32 time;
    u8 pad4[0x1C];
} Unk16D958;

extern Unk16D958 D_0016D958[];

Unk16D958 *func_0012C240(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (D_0016D958[i].time <= 0.0f) {
            break;
        }
    }
    return i < 0x80 ? &D_0016D958[i] : NULL;
}
