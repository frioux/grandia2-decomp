#include "common.h"
#include "field_obj.h"

void ObjMoveTo(FieldMover *m, NJS_VECTOR *to) {
    f32 x, y, z;

    z = to->z;
    y = to->y;
    x = to->x;
    m->moved.x = x - m->pos.x;
    m->moved.y = y - m->pos.y;
    m->moved.z = z - m->pos.z;
    m->pos.x = x;
    m->pos.y = y;
    m->pos.z = z;
}
