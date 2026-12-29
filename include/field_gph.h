/* The field's models and their parts. */
#ifndef FIELD_GPH_H
#define FIELD_GPH_H

#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 angle[3];
} Turned18;

typedef struct {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
    s16 motion;
    u8 pad3A[6];
    f32 frame;
} Animated;

typedef s32 IVECTOR[3];

/* the flags of a model and of its parts, Ninja's evaluation flags */
#define MODEL_UNIT_POS 1        /* the position is not applied */
#define MODEL_UNIT_ANG 2        /* nor the angle */
#define MODEL_UNIT_SCL 4        /* nor the scale */
#define MODEL_HIDDEN 8

/* A part of a model, as ChrModelFindPart and ChrModelGetPartByIndex give it. */
typedef struct FieldModelPart {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 ang[3];    /* 0x10000 is a turn */
    f32 scl[3];
    u8 unk30[2];
    u16 drawFlags;
    u8 unk34[2];
    u16 unk36;
    u16 attr;
    u16 gsFlags;
    union {
        f32 color[3];
        struct {
            f32 u;
            f32 v;
        } scroll;  /* of a part with a scrolling texture */
    } shade;
    f32 ambient[3];
    f32 cullSphere[4];
} FieldModelPart;

/* A node of a model's tree; one of kind 0x1001 has a single child. */
typedef struct ModelTreeNode {
    s16 kind;
    u8 pad2[0x2];
    u32 flags;              /* MODEL_* */
    struct ModelTreeNode *only;
    u8 padC[0x24];
    struct ModelTreeNode *child;
    struct ModelTreeNode *sibling;
} ModelTreeNode;

#endif
