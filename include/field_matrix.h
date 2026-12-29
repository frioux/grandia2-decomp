/* The field's matrix functions, on the top of the Ninja matrix stack (src/field/field_matrix.c). */
#ifndef FIELD_MATRIX_H
#define FIELD_MATRIX_H

#include "common.h"
#include "field_vec.h"

/* a point of four f32s by the whole matrix; in and out may be the same */
void MtxTransformFull(void *in, void *out);

/* as MtxTransformFull without the fourth, but it stores nothing (looks unintended) */
void MtxTransformInPlace(f32 *v);

s32 MtxLoad(f32 *matrix);
/* puts a point transformed by the matrix in its last row: a translation */
void MtxSetTranslationVec(f32 *pos);
void MtxTranslate(f32 x, f32 y, f32 z);
void MtxTranslateVec(f32 *pos);
void MtxRotateXYZ(s32 x, s32 y, s32 z);
void MtxRotate(s32 x, s32 y, s32 z);
void MtxRotateVec(s32 *angle);
void MtxScaleV(f32 *scale);

/* Not written: these only print a message. */
void MtxPushMatrix(s32 matrix);
void MtxTransScale(f32 x, f32 y, f32 z);
void MtxScale(f32 x, f32 y, f32 z);

void MtxSinCos(s32 angle, f32 *sine, f32 *cosine);

#endif
