#include "common.h"

typedef struct  {
    s32 mode;
    s32 unk4;
    s32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
} Unk165C88;
extern Unk165C88 btlCameraShake;

void BtlCamShakeStart(s32 a, s32 b, f32 x, f32 y, f32 z, f32 w) {
    if (((a == 0) && (y == 0.0f)) && (w == 0.0f)) {
        btlCameraShake.mode = 0;
        btlCameraShake.unk1C = (btlCameraShake.unk20 = 0.0f);
        return;
    }
    if (b == 0) {
        btlCameraShake.mode = 1;
    } else {
        btlCameraShake.mode = 2;
    }
    btlCameraShake.unk8 = a;
    btlCameraShake.unk4 = a;
    btlCameraShake.unkC = x;
    btlCameraShake.unk10 = y;
    btlCameraShake.unk14 = z;
    btlCameraShake.unk18 = w;
    btlCameraShake.unk24 = (btlCameraShake.unk28 = 0.0f);
}
