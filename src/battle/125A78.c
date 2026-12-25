#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x38];
    s32 unk3C;
} Unk1656E8;

extern Unk1656E8 D_001656E8;

f32 func_00125A78(void) {
    f32 c = (*(f32 (**)(s32))0x100A44)((s32)(D_001656E8.unk3C * 0.5f));
    f32 s = (*(f32 (**)(s32))0x100598)((s32)(D_001656E8.unk3C * 0.5f));

    return s / c * 0.57735026f;
}
