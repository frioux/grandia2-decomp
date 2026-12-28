#include "common.h"
#include "slots.h"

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
    S22C9F0Info *info = (*(S22C9F0Info *(**)(s32))func_0025EAD0Slot)(0);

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

typedef struct {
    f32 x;
    u8 pad4[0x10];
    f32 y;
} S249864;

extern S249864 *D_00249864;
extern s16 D_0023B382;
extern f32 D_0023B838[];
extern f32 D_0023B858[][4];
extern s16 D_00249876;
extern s16 D_00249874;
extern f32 func_0022DD60(f32);

void func_0022CAC8(void) {
    f32 v;
    f32 r;

    if (D_00249864->x <= 0.0f) {
        v = func_0022DD60(30.0f);
        D_00249864->y = D_0023B838[D_0023B382] + v;
        return;
    }
    if (D_00249876 <= 0) {
        D_00249876 = (s32)func_0022DD60(60.0f) + 90;
        r = syRand() * (1.0f / 32768.0f);
        if (r < 0.2) {
            D_00249874 = 0;
        } else if (r < 0.5) {
            D_00249874 = 1;
        } else if (r < 0.8) {
            D_00249874 = 2;
        } else {
            D_00249874 = 3;
        }
    }
    D_00249876--;
    v = func_0022DD60(30.0f);
    D_00249864->y = D_0023B858[D_0023B382][D_00249874] + v;
}
