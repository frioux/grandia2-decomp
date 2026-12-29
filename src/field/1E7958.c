#include "common.h"
#include "field_light.h"

void LightSetDirectionXYZOccOp(FieldLight *light, f32 x, f32 y, f32 z) {
    light->unk10[0] = x;
    light->unk10[1] = y;
    light->unk10[2] = z;
}
