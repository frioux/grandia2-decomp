#include "common.h"
#include "field_light.h"
#include "slots.h"

extern void TexEntryClear(s32);
extern s32 TexEntryFind(s32);

void FieldFreeLoadingSign(void) {
    s32 handle = TexEntryFind(0x1002);

    if (handle != 0) {
        (*(s32 (**)(s32))njReleaseTextureNumSlot)(handle);
        TexEntryClear(handle);
    }
}

void LightSetColorState(FieldLight *light, f32 x, f32 y, f32 z) {
    light->color[0] = x;
    light->color[1] = y;
    light->color[2] = z;
}
