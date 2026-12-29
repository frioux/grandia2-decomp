#include "common.h"
#include "field_light.h"

void LightGetDirectionOccOp(FieldLight *light, f32 *out) {
    *out++ = light->direction[0];
    out[0] = light->direction[1];
    out[1] = light->direction[2];
}
