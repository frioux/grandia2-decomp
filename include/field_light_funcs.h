/*
 * The accessors of a light that several of the field's source files hold, each
 * its own copy: see field_vec_funcs.h.
 *
 *     #define LIGHT_SUFFIX Draw
 *     #define LightGetColor func_00217BB8
 *     #include "field_light_funcs.h"
 *
 * LightGetColor is a guess at the empty function's name; it is given in full
 * until the copies have their names.
 */
#ifndef LIGHT_SUFFIX
#error "define LIGHT_SUFFIX, the name of this file's copies"
#endif

#include "field_light.h"

#define LIGHT_PASTE_2(a, b) a##b
#define LIGHT_PASTE(a, b) LIGHT_PASTE_2(a, b)
#define LIGHT_NAME(name) LIGHT_PASTE(name, LIGHT_SUFFIX)

#define LightSetColor LIGHT_NAME(LightSetColor)
#define LightSetDirection LIGHT_NAME(LightSetDirection)
#define LightGetDirection LIGHT_NAME(LightGetDirection)
#define LightSetDirectionXYZ LIGHT_NAME(LightSetDirectionXYZ)
#define LightGetDirectionXYZ LIGHT_NAME(LightGetDirectionXYZ)
#define LightSetIntensity LIGHT_NAME(LightSetIntensity)
#define LightGetIntensity LIGHT_NAME(LightGetIntensity)
#ifndef LightSetSpotAngles
#define LightSetSpotAngles LIGHT_NAME(LightSetSpotAngles)
#endif
#define LightSetRange LIGHT_NAME(LightSetRange)
#define LightSetPosition LIGHT_NAME(LightSetPosition)
#define LightGetPosition LIGHT_NAME(LightGetPosition)
#define LightSetPositionXYZ LIGHT_NAME(LightSetPositionXYZ)
#define LightGetPositionXYZ LIGHT_NAME(LightGetPositionXYZ)
#define LightOn LIGHT_NAME(LightOn)
#define LightOff LIGHT_NAME(LightOff)

void LightSetColor(FieldLight *light, f32 r, f32 g, f32 b) {
    light->color[0] = r;
    light->color[1] = g;
    light->color[2] = b;
}

/* does nothing */
void LightGetColor(void) {
}

void LightSetDirection(FieldLight *light, f32 *v) {
    light->direction[0] = *v++;
    light->direction[1] = *v;
    light->direction[2] = v[1];
}

void LightGetDirection(FieldLight *light, f32 *out) {
    *out++ = light->direction[0];
    *out = light->direction[1];
    out[1] = light->direction[2];
}

void LightSetDirectionXYZ(FieldLight *light, f32 x, f32 y, f32 z) {
    light->direction[0] = x;
    light->direction[1] = y;
    light->direction[2] = z;
}

void LightGetDirectionXYZ(FieldLight *light, f32 *out) {
    *out = light->direction[0];
    *out = light->direction[1]; /* the same place three times, as on the disc */
    *out = light->direction[2];
}

void LightSetIntensity(FieldLight *light, f32 a, f32 b) {
    light->intensity[0] = a;
    light->intensity[1] = b;
}

void LightGetIntensity(FieldLight *light, f32 *a, f32 *b) {
    *a = light->intensity[0];
    *b = light->intensity[1];
}

void LightSetSpotAngles(FieldLight *light, f32 a, f32 b) {
    light->spotAngle[0] = a;
    light->spotAngle[1] = b;
}

void LightSetRange(FieldLight *light, f32 a, f32 b) {
    light->range[0] = a;
    light->range[1] = b;
}

void LightSetPosition(FieldLight *light, f32 *pos) {
    light->pos[0] = *pos++;
    light->pos[1] = *pos;
    light->pos[2] = pos[1];
}

void LightGetPosition(FieldLight *light, f32 *out) {
    *out++ = light->pos[0];
    *out = light->pos[1];
    out[1] = light->pos[2];
}

void LightSetPositionXYZ(FieldLight *light, f32 x, f32 y, f32 z) {
    light->pos[0] = x;
    light->pos[1] = y;
    light->pos[2] = z;
}

void LightGetPositionXYZ(FieldLight *light, f32 *x, f32 *y, f32 *z) {
    *x = light->pos[0];
    *y = light->pos[1];
    *z = light->pos[2];
}

void LightOn(FieldLight *light) {
    light->flags |= 1;
}

void LightOff(FieldLight *light) {
    light->flags &= ~1;
}
