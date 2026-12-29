#include "common.h"
#include "field_occ.h"
#include "field_light.h"

void FieldLightGetPosXYZMove(FieldLight *light, f32 *x, f32 *y, f32 *z) {
    *x = light->pos[0];
    *y = light->pos[1];
    *z = light->pos[2];
}

void FieldLightEnableMove(FieldLight *light) {
    light->flags |= 1;
}

void FieldLightDisableMove(FieldLight *light) {
    light->flags &= ~1;
}

void OccForwardStartDefault(OccEntry *o) {
    o->timer = 1;
}
