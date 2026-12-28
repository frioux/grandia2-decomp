#include "common.h"
#include "field_light.h"

void func_001781F0(FieldLight *light, f32 *v) {
    light->unk10[0] = *v++;
    light->unk10[1] = *v;
    light->unk10[2] = v[1];
}

void func_00178210(FieldLight *light, f32 *out) {
    *out++ = light->unk10[0];
    *out = light->unk10[1];
    out[1] = light->unk10[2];
}
