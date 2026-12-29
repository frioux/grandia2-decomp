/*
 * What the field's source files share for their own copies of the vector
 * helpers and, in several, of the functions that place a model's nodes.
 */
#ifndef FIELD_PARTS_H
#define FIELD_PARTS_H

#include "common.h"
#include "field_matrix.h"
#include "field_model.h"
#include "field_obj.h"
#include "slots.h"

#define FIELD_MOTION_LOOP 0x800 /* in FieldObj2.flags */

typedef struct {
    f32 x, y, z, w;
} FieldVec4;

#endif
