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

extern Unk165C88 D_00165C88;
extern Unk1656E8 btlCameraShot;
extern s32 D_00165738[];
extern f32 func_00125A78(void);
extern void CameraStart(s32, s32, s32, s32);

void func_001259E8(void) {
    njInitCamera(D_00165738);
    D_00165738[7] = 0x2000;
    btlCameraShot.unk0 = 0;
    btlCameraShot.unk3C = 0x2000;
    btlCameraShot.unk40 = func_00125A78();
    CameraStart(1, 0, 0, 0);
    btlCameraShot.unk44 = 0;
    btlCameraShot.unk48 = 0;
    D_00165C88.mode = 0;
    D_00165C88.unk1C = D_00165C88.unk20 = 0.0f;
}
