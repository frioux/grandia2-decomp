/* Ninja's texture lists and sprites, for the main executable.  The overlays'
 * headers (field_draw.h, title_menu.h) declare the same ones. */
#ifndef NJ_SPRITE_H
#define NJ_SPRITE_H

#include "ninja.h"

/* a list of textures, as njSetTexture takes it */
typedef struct {
    void *filename;
    u32 attr;
    u32 texaddr; /* 0 until loaded */
} NJS_TEXNAME;

typedef struct NJS_TEXLIST {
    NJS_TEXNAME *textures;
    s32 nbTexture;
} NJS_TEXLIST;

/* one rectangle of a sprite's sheet */
typedef struct {
    s16 sx, sy;
    s16 cx, cy;
    s16 u1, v1;
    s16 u2, v2;
    s16 texid;
    u16 attr;
} NJS_TEXANIM;

typedef struct {
    NJS_VECTOR p;
    f32 sx, sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;

#endif
