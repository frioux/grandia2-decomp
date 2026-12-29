#include "common.h"
#include "field_light.h"

void func_001E7918(FieldLight *light, f32 *v) {
    light->unk10[0] = *v++;
    light->unk10[1] = v[0];
    light->unk10[2] = v[1];
}
