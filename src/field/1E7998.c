#include "common.h"
#include "field_light.h"

void func_001E7998(FieldLight *light, f32 *x, f32 *y) {
    *x = light->unk3C[0];
    *y = light->unk3C[1];
}

void func_001E79B0(FieldLight *light, f32 x, f32 y) {
    light->unk34[0] = x;
    light->unk34[1] = y;
}

void func_001E79C0(FieldLight *light, f32 x, f32 y) {
    light->unk1C[0] = x;
    light->unk1C[1] = y;
}
