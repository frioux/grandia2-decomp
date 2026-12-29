/*
 * A model tree node of the Ninja library and the helpers the field's source
 * files each carry for turning it in degrees. Names are inferred.
 */
#ifndef FIELD_OBJ_H
#define FIELD_OBJ_H

#include "common.h"
#include "ninja.h"

typedef struct {
    u32 flags;
    void *model;
    f32 pos[3];
    s32 ang[3]; /* 0x10000 is a turn */
    f32 scl[3];
} FieldObj;

/* A second kind of node, with the same members four bytes further on. */
typedef struct {
    u32 unk0[3];
    f32 pos[3];
    s32 ang[3];
    f32 scl[3];
    u8 unk30[2];
    u16 flags;
    u8 unk34[2];
    u8 alpha;
    u8 unk37;
    s16 motion;
    u8 unk3A[6];
    f32 frame;
} FieldObj2;

/* A model as the motion code sees it. */
typedef struct {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
    u16 motion;
    u8 pad3A[6];
    f32 frame;
} FieldModel;

/* A node that keeps how far its last move took it. */
typedef struct {
    u8 pad0[8];
    NJS_VECTOR pos;
    u8 pad14[0x34];
    NJS_VECTOR moved;
} FieldMover;

/* A node that remembers the last step of its position. */
typedef struct {
    u32 flags;
    void *model;
    f32 pos[3];
    u8 pad14[0x34];
    f32 delta[3];
} FieldObjMoved;

#endif
