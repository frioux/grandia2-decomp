#include "common.h"
#include "slots.h"

typedef struct {
    s32 mode;
    u8 pad4[0x18];
    f32 unk1C;
    f32 unk20;
} Unk165C88;

typedef struct {
    s32 unk0;
    u8 pad4[0x38];
    s32 unk3C;
    f32 unk40;
    s32 unk44;
    s32 unk48;
} Unk1656E8;

extern Unk165C88 btlCameraShake;
extern Unk1656E8 btlCameraShot;
extern s32 btlCameraView[];
extern f32 BtlCamFovScale(void);
extern void CameraStart(s32, s32, s32, s32);

void BtlCamInit(void) {
    njInitCamera(btlCameraView);
    btlCameraView[7] = 0x2000;
    btlCameraShot.unk0 = 0;
    btlCameraShot.unk3C = 0x2000;
    btlCameraShot.unk40 = BtlCamFovScale();
    CameraStart(1, 0, 0, 0);
    btlCameraShot.unk44 = 0;
    btlCameraShot.unk48 = 0;
    btlCameraShake.mode = 0;
    btlCameraShake.unk1C = btlCameraShake.unk20 = 0.0f;
}
