#include "common.h"

f32 CamAngleWrap180(f32 a) {
    if (a > 0.0f) {
        while (a > 180.0f) {
            a -= 360.0f;
        }
    } else {
        while (a < -180.0f) {
            a += 360.0f;
        }
    }
    return a;
}

typedef struct {
    s32 unk0;
    u8 pad4[0x24];
} S2126F0Entry;

typedef struct {
    u8 pad0[0x18];
    S2126F0Entry entries[3];
} S2126F0List;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} S2126F0A;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} S2126F0B;

extern S2126F0List D_249078;
extern S2126F0List D_2490F0;
extern S2126F0List D_249190;
extern S2126F0B D_249168;
extern S2126F0B D_249208;
extern S2126F0B D_249230;
extern S2126F0A D_249258;
extern S2126F0A D_249278;
extern s8 gCamTiltEnabled;
extern void CamScrSaveCamera(s32);
extern void CamLockSet(s32, s32);

void CamScrReset(u16 *arg0) {
    s32 i;

    CamScrSaveCamera(0);
    for (i = 0; i < 3; i++) {
        D_249078.entries[i].unk0 = 0;
        D_2490F0.entries[i].unk0 = 0;
        D_249190.entries[i].unk0 = 0;
        D_249168.unk18 = 0;
        D_249208.unk18 = 0;
        D_249230.unk18 = 0;
        D_249258.unk14 = 0;
        D_249278.unk14 = 0;
    }
    CamLockSet(0, 1);
    CamLockSet(1, 1);
    *arg0 &= ~8;
    gCamTiltEnabled = 0;
}
