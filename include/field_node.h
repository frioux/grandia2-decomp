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

typedef struct FieldNode {
    u16 flags;
    u16 part;                       /* its id, 0 for none */
    u32 state;
    FieldNodeModel *model;          /* with FIELD_NODE_BOUNDS the node it links to */
    f32 pos[3];                     /* the sphere's centre with FIELD_NODE_BOUNDS */
    s32 angle[3];                   /* and angle[0] its radius */
    f32 scale[3];
    struct FieldNode *child;
    struct FieldNode *next;
    u16 command;
    s16 hidden;                     /* bit 0, set by ChrModelSetPartsHidden */
    f32 scrollU;
    f32 scrollV;
} FieldNode;

extern void MtxTranslateVec(f32 *pos);
extern void MtxRotateVec(s32 *angle);
extern void MtxScaleV(f32 *scale);
extern void FieldNodeDraw(FieldNode *node);

#endif
