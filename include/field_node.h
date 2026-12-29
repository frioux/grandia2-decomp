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

typedef struct {
    s32 shape;                      /* vertex data a face animation swaps */
    s16 *keys;
    f32 centre[3];
    f32 radius;
} FieldNodeModel;

typedef struct FieldNode {
    u16 flags;
    u16 pad2;
    s32 state;
    union {
        FieldNodeModel *model;
        struct FieldNode *link;     /* with FIELD_NODE_BOUNDS */
    } u;
    f32 pos[3];                     /* the sphere's centre with FIELD_NODE_BOUNDS */
    s32 angle[3];                   /* and angle[0] its radius */
    f32 scale[3];
    struct FieldNode *child;
    struct FieldNode *next;
    u16 command;
    u16 pad3A;
    f32 scrollU;
    f32 scrollV;
} FieldNode;

extern void MtxTranslateVec(f32 *pos);
extern void MtxRotateVec(s32 *angle);
extern void MtxScaleV(f32 *scale);
extern void FieldNodeDraw(FieldNode *node);

#endif
