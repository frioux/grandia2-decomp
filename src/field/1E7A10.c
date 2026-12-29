#include "common.h"
#include "field_light.h"

void LightSetPositionXYZOccOp(FieldLight *light, f32 x, f32 y, f32 z) {
    light->pos[0] = x;
    light->pos[1] = y;
    light->pos[2] = z;
}
