#include "common.h"

typedef struct {
    f32 unk0;
    u8 pad4[0xC];
    s32 unk10;
    f32 unk14;
} S249860;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
} S22C9F0Pad;

typedef struct {
    u8 pad0[0x18];
    u16 unk18;
} S22C9F0Info;

extern S22C9F0Pad *gFieldPad;
extern S249860 *D_00249860;
extern s16 D_0023B394;

void func_0022C9F0(void) {
    S22C9F0Info *info = (*(S22C9F0Info *(**)(s32))0x101614)(0);

    if ((gFieldPad->unk10 & 4) && D_00249860->unk0 < 65535.0f) {
        D_0023B394 = 6;
        D_00249860->unk10 += 6;
        if (D_00249860->unk10 > 100) {
            D_00249860->unk10 = 100;
        }
    }
    if (D_0023B394 > 0 || D_00249860->unk0 <= 0.0f) {
        D_0023B394--;
        D_00249860->unk14 = 0.0f;
    } else {
        D_00249860->unk14 = info->unk18;
    }
}
