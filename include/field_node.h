#ifndef FIELD_NODE_H
#define FIELD_NODE_H

/* a node of a model's tree */

#define FIELD_NODE_BOUNDS 0x1000 /* a bounding sphere in front of the node it links to */

/* state bits */
#define FIELD_NODE_NO_TRANSLATE 0x01
#define FIELD_NODE_NO_ROTATE    0x02
#define FIELD_NODE_NO_SCALE     0x04
#define FIELD_NODE_NO_DRAW      0x08
#define FIELD_NODE_NO_CHILDREN  0x10
#define FIELD_NODE_STATIC       0x40 /* placed by its own transform, not by a motion */
#define FIELD_NODE_NO_SHAPE     0x80 /* nor are its vertices moved by one */

/* Ninja's NJS_CNK_MODEL */
typedef struct {
    s32 *vlist;                     /* the vertex chunks, or what a shape motion made of them */
    s16 *plist;                     /* the polygon chunks */
    f32 centre[3];
    f32 radius;
} FieldNodeModel;

/* bits of FieldNode.command, how it is drawn: 0 as the rest of the model */
#define NODE_MODE_ON           0x02 /* the bits below count */
#define NODE_MODE_4            0x04 /* turns something of the library's off: func_0025DD50 */
#define NODE_MODE_BILLBOARD    0x08 /* turned to the camera, */
#define NODE_MODE_CAMERA_PITCH 0x10 /* by the camera's pitch, not by where it is seen */
#define NODE_MODE_UNLIT        0x20 /* in its own colours, without fog */
#define NODE_MODE_FLAT_LIGHT   0x40 /* by the map's light alone */
#define NODE_MODE_SCROLL       0x80 /* its texture moves by scrollU, scrollV */
#define NODE_MODE_LIGHT(mode)          (((mode) >> 8) & 3)  /* 1 to 3: easy, simple, Ga multi */
#define NODE_MODE_POINT_LIGHTS         0xC00
#define NODE_MODE_SPECULAR_LEVEL(mode) (((mode) >> 12) & 3)
#define NODE_MODE_SPECULAR_MODE(mode)  (((mode) >> 14) & 3)

/* the head of a chunk of vertices; they follow it */
typedef struct {
    s16 type;                       /* NJD_CV_... */
    s16 size;
    s16 offset;
    s16 count;
} VertexChunk;

typedef struct FieldNode {
    u16 flags;
    u16 part;                       /* its id, 0 for none */
    u32 state;
    FieldNodeModel *model;          /* with FIELD_NODE_BOUNDS the node it links to */
    f32 pos[3];                     /* the sphere's centre with FIELD_NODE_BOUNDS */
    s32 angle[3];                   /* the first is the radius, an f32, with FIELD_NODE_BOUNDS */
    f32 scale[3];
    struct FieldNode *child;
    struct FieldNode *next;
    u16 command;                    /* NODE_MODE_... */
    s16 hidden;                     /* bit 0, set by ChrModelSetPartsHidden */
    f32 scrollU;
    f32 scrollV;
} FieldNode;

#define FIELD_NODE_RADIUS(node) (*(f32 *) (node)->angle)

#include "field_matrix.h"
extern void FieldNodeDraw(FieldNode *node);

#endif
