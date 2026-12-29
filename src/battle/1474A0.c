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
    s32 unk4;
    s32 step;
} Script;

extern void BtlStartCamDefaultZoom(Camera *camera, Script *script);
extern void CameraStart(s32 a, s32 b, s32 c, void (*f)(Camera *, Script *));

void BtlStartCamDefault(Camera *camera, Script *script) {
    if (script->step != 0) {
        CameraStart(0, 0xA0, 0, BtlStartCamDefaultZoom);
        return;
    }
    camera->unk54 = 0;
    camera->unk4C = 0x4000;
    camera->unk50 = 0;
    camera->unk58 = 1280.0f;
    script->step++;
    camera->unk38 = 40.0f;
    camera->unk3C = 0;
    camera->unk34 = 0;
}
