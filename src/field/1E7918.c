#include "common.h"
#include "field_light.h"

void LightSetDirectionOccOp(FieldLight *light, f32 *v) {
    light->unk10[0] = *v++;
    light->unk10[1] = v[0];
    light->unk10[2] = v[1];
}
