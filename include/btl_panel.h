#ifndef BTL_PANEL_H
#define BTL_PANEL_H

#include "ninja.h"

/* A window's panel: a shaded, slanted box behind its text. */
typedef struct {
    f32 width;
    f32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 z;
    s32 kind;
    NJS_COLOR top[2];
    NJS_COLOR bottom[2];
} Panel;

#endif
