/* The battle's small tools (src/battle/btl_util.c): colours, and lines and
 * circles on the ground. */
#ifndef BTL_UTIL_H
#define BTL_UTIL_H

#include "common.h"

/* a place on the ground, and a line between two */
typedef struct {
    f32 x, z;
} GroundPoint;

typedef struct {
    f32 x0, z0;
    f32 x1, z1;
} GroundLine;

typedef struct {
    f32 x, z;
    f32 radius;
} GroundCircle;

/* where a line crosses a circle; the second is the one nearer its beginning */
typedef struct {
    GroundPoint far;
    GroundPoint near;
} GroundCrossing;

/* the hue is an angle: 0x10000 for all round */
extern u32 UtilHsvToRgb(s32 hue, f32 saturation, f32 value);
extern void UtilRgbToHsv(u32 color, s32 *hue, f32 *saturation, f32 *value);

extern s32 BtlSegIntersect(GroundPoint *out, GroundLine *a, GroundLine *b);
/* bit 0: the line holds the far crossing, bit 1: the near one */
extern s32 BtlCircleSegIntersect(GroundCrossing *out, GroundCircle *circle, GroundLine *line);

#endif
