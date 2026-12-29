/*
 * What the field's source files share for their own copies of the vector
 * helpers and, in several, of the functions that place a model's nodes.
 */
#ifndef FIELD_PARTS_H
#define FIELD_PARTS_H

#include "common.h"
#include "field_obj.h"
#include "slots.h"

#define FIELD_MOTION_LOOP 0x800 /* in FieldObj2.flags */

typedef struct {
    u32 id;
    u32 frames;
} ChrMotion;

typedef struct {
    f32 x, y, z, w;
} FieldVec4;

f32 VuVecDot(f32 *a, f32 *b); /* dot product */
f32 InvSqrt(f32 x);           /* 1 / sqrt */
void MtxPushMatrix(s32 matrix);
void MtxTransformFull(FieldVec4 *out, FieldVec4 *in);

#endif
