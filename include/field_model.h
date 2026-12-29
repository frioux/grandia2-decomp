/*
 * The field's models. A loaded model (PoolModel, field_mdlpool.h) has a tree of
 * nodes and its motions; a character's model is made from one, with nodes of its
 * own, and has a place, a motion it plays and a colour.
 */
#ifndef FIELD_MODEL_H
#define FIELD_MODEL_H

#include "common.h"
#include "field_node.h"
#include "field_tex.h"
#include "ninja.h"

/* a motion as the library reads it: Ninja's NJS_CNK_MOTION */
typedef struct {
    s32 *data;    /* per node, where its keys are and how many */
    u32 frames;
    u16 type;     /* the elements it moves, CHR_MOTION_... */
    union {
        u16 info; /* bits 0-3: elements per node; bits 6-7: interpolation */
        u8 elements;
    } u;
} ChrMotion;

#define CHR_MOTION_POS   0x0001
#define CHR_MOTION_ANGLE 0x0002
#define CHR_MOTION_SCALE 0x0004
#define CHR_MOTION_QUAT  0x2000

/* a line of a model's list of motions, which ends with number 0 */
typedef struct {
    s32 number;
    ChrMotion *motion;
    ChrMotion *shape; /* moves the vertices: the faces */
    void *cues;       /* its "GAMT" chunk: the sounds and objects it sets off */
} ChrMotionEntry;

/* what a loaded model says of one of its nodes */
typedef struct {
    u16 part;   /* its id, 0 for none */
    u16 option; /* 1: not drawn; the rest goes to the node's draw mode */
} ModelPartOption;

typedef struct {
    u16 count;
    ModelPartOption nodes[1];
} ModelPartOptions;

/* the nodes of a character's tree that have ids, up to an entry with id 0 */
typedef struct {
    struct {
        u16 id;
        u16 node;
    } entries[1];
} ChrModelParts;

/* bits of ChrModel.attr */
#define CHR_MODEL_BLACK      0x0001 /* fades to nothing, not to the light */
#define CHR_MODEL_NO_CULL    0x0002
#define CHR_MODEL_LIGHT_MODE 0x0018
#define CHR_MODEL_COLOR      0x0040 /* lit by its own colour */
#define CHR_MODEL_ATTACHED   0x0080 /* drawn from the matrix it is attached to */
#define CHR_MODEL_PAUSED     0x0100
#define CHR_MODEL_HOLD_END   0x0200 /* stays at the last frame when the motion ends */
#define CHR_MODEL_MOTION     0x0400 /* has a motion */
#define CHR_MODEL_LOOP       0x0800
#define CHR_MODEL_PLAYING    0x1000
#define CHR_MODEL_ON_GROUND  0x2000 /* its shadow lies on the ground under it, however high it is */

#define CHR_MOTION_SECOND 0x80 /* in a motion's number: from the second list */

typedef struct ChrModel {
    s16 unk0;      /* cleared as a model is placed; never read */
    s16 id;
    s32 flags;     /* FIELD_NODE_NO_TRANSLATE to FIELD_NODE_NO_DRAW */
    f32 pos[3];
    s32 ang[3];    /* 0x10000 is a turn */
    f32 scl[3];
    FieldNode *root;
    u16 partCount;
    u16 attr;      /* CHR_MODEL_... */
    u16 blend;
    u8 alpha;
    u8 dim;        /* 0 to 4, how far areas of kind 4 have dimmed its light */
    s16 motion;
    s16 unk3A;     /* never read */
    struct PoolModel *source;
    f32 frame;
    f32 motSpeed;
    f32 delta[3];  /* its last step */
    f32 centre[3]; /* its bounds */
    f32 radius;
    TexList *texList;
    ChrModelParts *parts;
    f32 color[4];  /* intensity, red, green, blue */
    f32 *attached; /* the matrix, with CHR_MODEL_ATTACHED */
} ChrModel;

ChrMotion *ChrModelGetMotion(ChrModel *model, s32 number);
ChrMotionEntry *ChrModelFindMotion(ChrModel *model, s32 number);
FieldNode *ChrModelFindPart(ChrModel *model, s32 id);
void ChrModelDraw(ChrModel *model);

/* where a motion puts a node */
typedef struct {
    f32 pos[3];
    s32 angle[3];
} NodePose;

extern FieldNode *ChrModelGetPartByIndex(ChrModel *model, s32 index);
extern s32 ChrModelGetPartXform(ChrModel *model, s32 index, s32 number, f32 frame, NodePose *pose);

/* the map's object models; MAP_ID.INI's numbers are places in this list */
typedef struct {
    s32 count;
    ChrModel *items[0x40];
} FldObjList;

extern FldObjList *fldModelTable;

/* a part that has a model attached to it (part_tex.c) */
typedef struct {
    s32 uses;         /* the models attached, 0: this entry is free */
    ChrModel *owner;
    FieldNode *part;
    f32 matrix[16];
} PartTex;

extern PartTex *PartTexFindFree(void);
extern PartTex *PartTexFind(FieldNode *part);
extern void PartTexAttach(ChrModel *owner, s32 id, ChrModel *model);
extern void PartTexDetach(ChrModel *owner, s32 id, ChrModel *model);

#endif
