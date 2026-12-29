#include "common.h"
#include "field_light.h"

void LightGetPositionOccOp(FieldLight *light, f32 *pos) {
    *pos++ = light->pos[0];
    pos[0] = light->pos[1];
    pos[1] = light->pos[2];
}
