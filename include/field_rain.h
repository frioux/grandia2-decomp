/* The rain and the lens flare (src/field/rain.c). */
#ifndef FIELD_RAIN_H
#define FIELD_RAIN_H

#include "common.h"

/* what rain is started with */
typedef struct {
    f32 dropCount;   /* not used: FldRainStart works it out from the rate and the fall */
    f32 top;         /* where the drops start and end, from the point the camera looks at */
    f32 bottom;
    f32 spread;      /* how far from that point they fall */
    f32 dropRate;    /* drops a frame */
    f32 velocity[3];
    f32 streak;      /* the length of a drop's line */
    f32 splashMode;  /* RAIN_SPLASH_* */
} RainStart;

#define RAIN_SPLASH_FLAT 1 /* rings on the ground */
#define RAIN_SPLASH_UP   2 /* drops that jump up, turned to the camera */

/* the settings while it rains, as f32s in an array for the debug menu and the occasions.
   FldRainSetSetup takes a bit for each it is to change: 1 << RAIN_TOP and so on */
enum {
    RAIN_DROP_COUNT,   /* not changed by FldRainSetSetup */
    RAIN_TOP,
    RAIN_BOTTOM,
    RAIN_SPREAD,
    RAIN_DROP_RATE,
    RAIN_VELOCITY_X,
    RAIN_VELOCITY_Y,
    RAIN_VELOCITY_Z,
    RAIN_STREAK,
    RAIN_SPLASH_COUNT, /* nor this */
    RAIN_SPLASH_RATE,
    RAIN_TRI_CULL,     /* 1: skips triangles by their radius */
    RAIN_SHOW_ROOFS,   /* 1: draws the triangles that rain falls on */
    RAIN_SPLASH_MODE,
    RAIN_QUADS,        /* 1: draws some of the drops as splashes too */
    RAIN_SETUP_SIZE = 16
};

/* and its colours, s32s in the same way for FldRainGetFlags and FldRainSetFlags */
enum {
    RAIN_CAMERA_MODE,  /* 1: the drops move with the camera, 0: they lean with it */
    RAIN_ADDITIVE,
    RAIN_HEAD_ALPHA,
    RAIN_TAIL_ALPHA,
    RAIN_HEAD_SHADE,
    RAIN_TAIL_SHADE,
    RAIN_LOOK_SIZE
};

#define RAIN_ALL 0xFFFF

/* the flare is a row of eight pictures through the middle of the screen; its settings are
   f32s in an array too */
enum {
    LENS_FLARE_SCALE,
    LENS_FLARE_DEFAULT_DISTANCE,
    LENS_FLARE_DISTANCE, /* from the middle to the light */
    LENS_FLARE_ANGLE,    /* degrees */
    LENS_FLARE_SETUP_SIZE
};

/* where the light is on the screen */
typedef struct {
    f32 x;
    f32 y;
} LensFlareOffset;

/* one of the pictures */
typedef struct {
    s16 size;
    s16 distance;    /* along the row, for a flare of the default distance */
    s16 alpha;
    u16 flags;       /* LENS_FLARE_NEARER */
} LensFlarePart;

#define LENS_FLARE_NEARER 1 /* comes nearer as the light goes out */

#endif
