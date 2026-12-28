#include "common.h"
#include "field_obj.h"

void ObjMoveToXYZC(FieldMover *m, f32 x, f32 y, f32 z) {
    f32 dx = x - m->pos.x;
    f32 oldY = m->pos.y;
    f32 oldZ = m->pos.z;

    m->moved.z = z - oldZ;
    m->pos.x = x;
    m->moved.x = dx;
    m->moved.y = y - oldY;
    m->pos.y = y;
    m->pos.z = z;
}
