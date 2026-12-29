#include "common.h"
#include "field_light.h"

void func_001E7938(FieldLight *light, f32 *out) {
    *out++ = light->unk10[0];
    out[0] = light->unk10[1];
    out[1] = light->unk10[2];
}
