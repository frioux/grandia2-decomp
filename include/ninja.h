#ifndef NINJA_H
#define NINJA_H

#include "common.h"

/*
 * The Dreamcast port layer: Sega's Ninja API as this executable implements
 * it on the PS2. The type names are Ninja's; the layouts are what the code
 * shows.
 */

typedef struct {
    f32 x, y, z;
} NJS_VECTOR;

typedef NJS_VECTOR NJS_POINT3;

typedef struct {
    f32 x, y;
} NJS_POINT2;

typedef s32 Angle; /* 0x10000 to the turn */

typedef s32 NJS_ANGLE3[3];

/* a point and a direction */
typedef struct {
    f32 px, py, pz;
    f32 vx, vy, vz;
} NJS_LINE;

/* what njInitCamera fills in */
typedef struct {
    NJS_POINT3 pos;
    NJS_VECTOR vec; /* the way it looks */
    Angle roll;
    Angle ang;      /* of view */
    f32 nclip, fclip;
    NJS_VECTOR side; /* this port: the camera's own axes, that the */
    NJS_VECTOR up;   /* roll and interest calls turn */
} NJS_CAMERA;

/* njGetSystemAttr's and njSetSystemAttr's copy of the drawing state */
typedef struct {
    s32 textureFilter;
    s32 textureClamp;
    s32 textureFlip;
    s32 polygonCulling;
    s32 cheapShadow;
    u8 mipmapAdjust;
    u8 superSample;
    u8 blendSrc;
    u8 blendDst;
    u8 unk18;
    u8 textureShading;
} NjSystemAttr;

/* Stores through the union are in no alias set of their own, so the compiler
 * keeps them in order with the stores around them. */
typedef union {
    u32 color;
    struct {
        u8 b, g, r, a;
    } argb;
    struct {
        s16 u, v;
    } tex;
} NJS_COLOR;

typedef struct {
    f32 a, r, g, b;
} NJS_ARGB;

/* the screen njSetScreen takes */
typedef struct {
    f32 dist;
    f32 w, h;
    f32 cx, cy;
} NJS_SCREEN;

/* A list of textures, as njSetTexture takes it. */
typedef struct {
    void *filename; /* or the NJS_TEXINFO, with NJD_TEXATTR_TYPE_MEMORY */
    u32 attr;
    u32 texaddr;    /* 0 until loaded */
} NJS_TEXNAME;

typedef struct NJS_TEXLIST {
    NJS_TEXNAME *textures;
    u32 nbTexture;
} NJS_TEXLIST;

/* the surface of a texture in memory */
typedef struct {
    s32 type;
    s32 bitDepth;
    s32 pixelFormat;
    s32 nWidth;
    s32 nHeight;
    s32 textureSize;
    s32 fSurfaceFlags;
    s32 pSurface; /* this port: where it is in GS memory */
    s32 pVirtual;
    s32 pPhysical;
} NJS_TEXSURFACE;

/* the start of a PVR file's PVRT chunk, after its length */
typedef struct {
    u32 format;
    u16 width, height;
} NjPvrtHeader;

/* a texture made from memory, as njSetTextureInfo fills it in */
typedef struct {
    void *texaddr;
    NJS_TEXSURFACE texsurface;
} NJS_TEXINFO;

/* one texture in memory, of the array njInitTexture takes */
typedef struct {
    u32 globalIndex;
    u32 bank;
    s32 tspparambuffer;
    s32 texparambuffer;
    s32 texaddr; /* set to 2 by the loader: this port keeps no address here */
    NJS_TEXINFO texinfo;
    u16 count;   /* the texture lists that name it */
    u16 dummy;
} NJS_TEXMEMLIST;

/* njSetTextureName attributes */
#define NJD_TEXATTR_GLOBALINDEX 0x00800000
#define NJD_TEXATTR_TYPE_MEMORY 0x40000000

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
    NJS_POINT3 p;
    f32 sx, sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;

typedef struct {
    NJS_POINT2 *p;
    void *col;
    void *tex;
    u32 num;
} NJS_POINT2COL;

/* a corner of the textured polygons of njDrawTexture */
typedef struct {
    f32 x, y, z;
    f32 u, v;
    NJS_COLOR col;
} NJS_TEXTURE_VTX;

/* the two corners njDrawQuadTexture takes, with their part of the texture */
typedef struct {
    f32 x1, y1, x2, y2;
    f32 u1, v1, u2, v2;
} NJS_QUAD_TEXTURE;

/* the form njDrawQuadTextureEx takes: a corner and two edges, on the screen
 * and in the texture */
typedef struct {
    f32 x, y, z;
    f32 vx1, vy1;
    f32 vx2, vy2;
    f32 unk1C;
    f32 tu, tv;
    f32 tvx1, tvy1;
    f32 tvx2, tvy2;
} NJS_QUAD_TEXTURE_EX;

/* a corner for njDrawPolygon */
typedef struct {
    f32 x, y, z;
    u32 col;
} NJS_POLYGON_VTX;

/* a material colour, each from 0 to 1 */
typedef struct {
    f32 a, r, g, b;
} NJS_ARGB;

/* a list of coloured points for the drawing functions */
typedef struct {
    NJS_VECTOR *p;
    NJS_COLOR *col;
    void *tex;
    s32 num;
} NJS_POINT3COL;

/* a model made of chunks */
typedef struct {
    s32 *vlist;             /* chunks of points, each starting with its kind and length */
    s16 *plist;             /* chunks of strips and materials */
    NJS_VECTOR center;
    f32 r;
} NJS_CNK_MODEL;

/* The chunks of a polygon list: a half word whose low byte says what follows.
 * The bits to be set on a strip are in the high byte of its first. */
#define NJD_BITSOFF  0x01 /* the half word alone */
#define NJD_CB_BA    0x01 /* of these: how to blend, */
#define NJD_CB_DA    0x02 /* the mipmap adjustment, */
#define NJD_CB_EXP   0x03 /* and the specular exponent */
#define NJD_TINYOFF  0x08 /* one more */
#define NJD_CT_TID   0x08 /* of these: the texture */
#define NJD_CV_VN    0x29 /* vertices with a normal: 6 words each */
#define NJD_CV_VN_D8 0x2A /* and a colour: 7 */
#define NJD_MATOFF   0x10 /* a count of half words and those, here and in strips */
#define NJD_STRIPOFF 0x40
#define NJD_CS       0x40 /* strips of points alone, */
#define NJD_CS_UVN   0x41 /* with texture coordinates of 0x100 to the texture, */
#define NJD_CS_UVH   0x42 /* or of 0x400 */
#define NJD_ENDOFF   0xFF

/* one node of a model tree; the drawing and motion code walk child and sibling */
typedef struct NJS_OBJECT {
    u32 evalflags; /* 1: no position, 2: no angle, 4: no scale, 8: not drawn,
                      0x10: no children, 0x20: angle order, 0x100: see below */
    void *model;
    NJS_VECTOR pos;
    NJS_ANGLE3 ang;
    NJS_VECTOR scl;
    struct NJS_OBJECT *child;
    struct NJS_OBJECT *sibling;
} NJS_OBJECT;

/* 4 by 4, row vectors: element [row * 4 + column] */
typedef f32 NJS_MATRIX[16];

/* one of the lights of the chunk model drawing; 0 sets all of 1 to 6 */
typedef struct {
    s32 flags; /* 1: on, or a position given in world space */
    f32 color[3];
    NJS_VECTOR pos;
    NJS_VECTOR viewPos; /* pos in view space, or as it is */
    f32 near, far;
} NjMultiLight;

/* the top of the matrix stack; a null matrix argument means this one */
extern f32 *njCurrentMatrix;

#ifndef njSin /* slots.h calls them through the table */
extern f32 njSin(s32 angle); /* sine */
extern f32 njCos(s32 angle); /* cosine */
#endif

/* turn rows i and j (row numbers times 4) by the angle with sine s, cosine c */
static __inline__ void njTurnRows(f32 *m, s32 i, s32 j, f32 s, f32 c) {
    f32 t;

    t = m[i + 0];
    m[i + 0] = t * c + m[j + 0] * s;
    m[j + 0] = m[j + 0] * c - t * s;

    t = m[i + 1];
    m[i + 1] = t * c + m[j + 1] * s;
    m[j + 1] = m[j + 1] * c - t * s;

    t = m[i + 2];
    m[i + 2] = t * c + m[j + 2] * s;
    m[j + 2] = m[j + 2] * c - t * s;

    t = m[i + 3];
    m[i + 3] = t * c + m[j + 3] * s;
    m[j + 3] = m[j + 3] * c - t * s;
}

/* about Y the rows are 0 and 2, turned the other way */
static __inline__ void njTurnRowsY(f32 *m, f32 s, f32 c) {
    f32 t;

    t = m[0];
    m[0] = t * c - m[8] * s;
    m[8] = m[8] * c + t * s;

    t = m[1];
    m[1] = t * c - m[9] * s;
    m[9] = m[9] * c + t * s;

    t = m[2];
    m[2] = t * c - m[10] * s;
    m[10] = m[10] * c + t * s;

    t = m[3];
    m[3] = t * c - m[11] * s;
    m[11] = m[11] * c + t * s;
}

/* the same for a single rotation, which reads both rows whole first */
static __inline__ void njTurnRowsWhole(f32 *m, s32 i, s32 j, f32 s, f32 c) {
    f32 a0 = m[i], a1 = m[i + 1], a2 = m[i + 2], a3 = m[i + 3];
    f32 b0 = m[j], b1 = m[j + 1], b2 = m[j + 2], b3 = m[j + 3];

    m[i] = a0 * c + b0 * s;
    m[i + 1] = a1 * c + b1 * s;
    m[i + 2] = a2 * c + b2 * s;
    m[i + 3] = a3 * c + b3 * s;
    m[j] = b0 * c - a0 * s;
    m[j + 1] = b1 * c - a1 * s;
    m[j + 2] = b2 * c - a2 * s;
    m[j + 3] = b3 * c - a3 * s;
}

static __inline__ void njTurnRowsWholeY(f32 *m, f32 s, f32 c) {
    f32 a0 = m[0], a1 = m[1], a2 = m[2], a3 = m[3];
    f32 b0 = m[8], b1 = m[9], b2 = m[10], b3 = m[11];

    m[0] = a0 * c - b0 * s;
    m[1] = a1 * c - b1 * s;
    m[2] = a2 * c - b2 * s;
    m[3] = a3 * c - b3 * s;
    m[8] = b0 * c + a0 * s;
    m[9] = b1 * c + a1 * s;
    m[10] = b2 * c + a2 * s;
    m[11] = b3 * c + a3 * s;
}

#endif
