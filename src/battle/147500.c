#include "common.h"

typedef struct {
    u8 unk0[0x34];
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    u8 unk40[0xC];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    f32 unk58;
} Camera;

typedef struct {
    s32 unk0;
    s32 frame;
    s32 step;
} Script;

extern void CameraStart(s32 a, s32 b, s32 c, s32 d);

void BtlStartCamDefaultZoom(Camera *camera, Script *script) {
    f32 t;

    switch (script->step) {
    case 0:
        camera->unk4C = 0x31C7;
        camera->unk50 = 0x8000;
        camera->unk54 = 0;
        script->frame = -0x48;
        camera->unk34 = 0;
        script->step++;
        camera->unk38 = 0;
        camera->unk3C = 0;
    case 1:
        script->frame++;
        t = script->frame * 0.25f;
        camera->unk58 = t * t * 1.5f + 470.0f;
        if (script->frame >= 0x58) {
            CameraStart(1, 0x40, 0, 0);
        }
        break;
    }
}
