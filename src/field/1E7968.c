#include "common.h"
#include "field_light.h"

/* Writes all three to the same place. */
void func_001E7968(FieldLight *light, f32 *out) {
    *out = light->unk10[0];
    *out = light->unk10[1];
    *out = light->unk10[2];
}

void func_001E7988(FieldLight *light, f32 x, f32 y) {
    light->unk3C[0] = x;
    light->unk3C[1] = y;
}
