/* The renderer's records (src/main/th_*.c): cached models and the strips read
 * from them, queued draw entries, and Ninja's chunk models and motions. */
#ifndef TH_RENDER_H
#define TH_RENDER_H

#include "common.h"
#include "ninja.h"
#include "nj_sprite.h"

/* Ninja's NJS_CNK_MODEL */
typedef struct {
    s32 *vlist; /* the vertex chunks */
    s16 *plist; /* the polygon chunks */
    NJS_VECTOR center;
    f32 r;
} NJS_CNK_MODEL;

/* Ninja's NJS_MOTION */
typedef struct {
    void *mdata; /* per node: where the keys of each element are, then how many */
    u32 nbFrame;
    u16 type;    /* the elements it moves, NJD_MTYPE_... */
    u16 inp_fn;  /* bits 0-3: elements per node */
} NJS_MOTION;

/* plist and vlist chunk codes (NJD_ENDOFF and the ranges are in ninja.h) */
#define NJD_CP     0x04 /* keep the plist that follows */
#define NJD_DP     0x05 /* draw a kept plist */
#define NJD_CM_D   0x11 /* material: diffuse, ambient, specular */
#define NJD_CM_A   0x12
#define NJD_CM_DA  0x13
#define NJD_CM_S   0x14
#define NJD_CM_DS  0x15
#define NJD_CM_DAS 0x17
#define NJD_CV     0x22 /* vertices: positions */
#define NJD_CV_VN  0x29 /* with normals */
#define NJD_CV_VN_D8 0x2A /* and colours */
#define NJD_CV_VN_NF 0x2C /* and weights */
#define NJD_CO     0x38 /* a volume */
#define NJD_CS     0x40 /* strips: plain, */
#define NJD_CS_UVN 0x41 /* with uv in 1/255 */
#define NJD_CS_UVH 0x42 /* or in 1/1023 */

#define NJD_MTYPE_POS_0      0x0001
#define NJD_MTYPE_ANG_1      0x0002
#define NJD_MTYPE_SCL_2      0x0004
#define NJD_MTYPE_VEC_3      0x0008
#define NJD_MTYPE_VERT_4     0x0010
#define NJD_MTYPE_NORM_5     0x0020
#define NJD_MTYPE_TARGET_3   0x0040
#define NJD_MTYPE_ROLL_6     0x0080
#define NJD_MTYPE_ANGLE_7    0x0100
#define NJD_MTYPE_COLOR_8    0x0200
#define NJD_MTYPE_INTENSITY_9 0x0400
#define NJD_MTYPE_SPOT_10    0x0800
#define NJD_MTYPE_POINT_11   0x1000
#define NJD_MTYPE_QUAT_1     0x2000

/* the bits of an NJS_OBJECT's evalflags */
#define NJD_EVAL_UNIT_POS 0x001 /* no position, */
#define NJD_EVAL_UNIT_ANG 0x002 /* angle */
#define NJD_EVAL_UNIT_SCL 0x004 /* or scale of its own */
#define NJD_EVAL_UNIT     (NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL)
#define NJD_EVAL_HIDE     0x008 /* not drawn */
#define NJD_EVAL_BREAK    0x010 /* its children are not walked */
#define NJD_EVAL_ZXY_ANG  0x020 /* the order of the angles */
#define NJD_EVAL_SKIP     0x040 /* not moved by a motion */
#define NJD_EVAL_CLIP     0x100 /* no children either when its model is clipped */

/* a run of polygons read from a plist, one of the 0x708 in thStripNodes */
typedef struct ThStripNode {
    u32 diffuse;
    u32 ambient;
    u32 specular;
    s32 strips;
    u32 texture;
    s16 attr;    /* the plist chunk's head; its high byte has the NJD_FST bits */
    u8 clamp;
    u8 flip;
    u32 flags;
    u32 blend;
    s32 kind;    /* the flags of its first vertex */
    s32 heapBlock;
    s32 unk28;
    struct ThStripNode *next;
    void *data;
} ThStripNode; /* size 0x34 */

/* what is kept of a model between frames, one of the 500 in thModelCache */
typedef struct {
    NJS_CNK_MODEL *model;
    s32 nodeCount;
    ThStripNode *nodes;
    u32 flags;
    s32 draws;
    s32 age;
} ThModelCache; /* size 0x18 */

/* a vertex of njVertexBuffer */
typedef struct {
    NJS_VECTOR pos;
    NJS_VECTOR normal;
    u8 unk18[0x8];
    f32 a, r, g, b;
    u8 unk30[0x8];
    s32 state;
    s32 flags;
} ThVertex; /* size 0x40 */

/* a queued draw: what to draw and the state it was queued under */
typedef struct {
    s32 flags;
    s32 matrix[16];
    s32 screenPacket;
    s32 constantMaterial;
    s32 blendMode;
    s32 drawType;
    s32 lightPacket;
    NJS_VECTOR pos; /* the model's centre or the sprite's place, in view space */
    s32 count;
    void *node;     /* what is drawn: a ThStripNode */
} ThDrawEntry; /* size 0x6C */

/* four words of a GIF or VIF packet */
typedef union {
    u64 d[2];
    u32 w[4];
    f32 f[4];
} ThQword;

/* a queued polygon, one of thPolygonEntries: __th_MakePolygonPacket's arguments
 * and the depth it sorts by */
typedef struct {
    void *texture;
    void *vertices;
    s32 count;
    s32 unkC;
    u32 flags; /* 0x8000: the movie picture instead */
    u32 clut;
    s32 unk18;
    f32 z;
} ThPolygonEntry; /* size 0x20 */

/* Ninja's 2D point lists */
typedef struct {
    f32 x, y;
} NJS_POINT2;

typedef struct {
    NJS_POINT2 *p;
    NJS_COLOR *col;
    NJS_COLOR *tex;
    u32 num;
} NJS_POINT2COL;

/* Ninja's NJS_ARGB */
typedef struct {
    f32 a, r, g, b;
} NJS_ARGB;

/* Ninja's vertices of 3D polygons: plain, textured, textured with offset colour */
typedef struct {
    f32 x, y, z;
    u32 col;
} NJS_POLYGON_VTX;

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 col;
} NJS_TEXTURE_VTX;

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 bcol, ocol;
} NJS_TEXTUREH_VTX;

/* one pooled colour, shared by the light packets that use it */
typedef struct {
    f32 r, g, b;
} ThColorPacket;

/* one positional light of a light set, in view space */
typedef struct {
    f32 near, far;
    f32 specular;
    ThColorPacket *color;
    NJS_VECTOR pos;
} ThLightPacket;

/* all the lights a queued draw is lit by */
typedef struct {
    s32 count; /* positional lights */
    ThLightPacket *lights[7];
    ThColorPacket *ambient;
    ThColorPacket *parallel; /* the parallel light's colour */
    f32 intensity;           /* of the parallel light */
    NJS_VECTOR direction;    /* of the parallel light, in view space */
    ThColorPacket *extra;
} ThLightSetPacket; /* size 0x3C */

/* th_pools.c (HeapNode: draw_heap.h) */
extern void thModelCacheClear(ThModelCache *cache);
extern void thDrawEntryClear(ThDrawEntry *entry);
extern void thStripNodeClear(ThStripNode *node);

/* one element's key of an NJS_MOTION: Ninja's NJS_MKEY_... */
typedef struct {
    u32 keyframe;
    f32 key[3];
} NJS_MKEY_F;

typedef struct {
    u32 keyframe;
    s32 key[3];
} NJS_MKEY_A;

typedef struct {
    u32 keyframe;
    f32 key[4];
} NJS_MKEY_QUAT;

typedef struct {
    u32 keyframe;
    s32 key;
} NJS_MKEY_A1;

typedef struct {
    u32 keyframe;
    void *key;
} NJS_MKEY_P;

/* Ninja's NJS_QUATERNION: real part, then the imaginary ones */
typedef struct {
    f32 re;
    f32 im[3];
} NJS_QUATERNION;

/* what njDrawSprite3D queues a sprite with */
typedef struct {
    NJS_SPRITE *sprite;
    f32 depth;
    u32 attr; /* 1: turned by sprite->ang, 2: constant material, 0x20: translucent */
} ThSpriteArg;

#endif
