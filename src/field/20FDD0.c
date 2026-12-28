#include "common.h"
#include "field_gph.h"

void func_0020FDD0(Turned18 *object, f32 *degrees) {
    degrees[0] = object->angle[0] * 360.0 / 65536.0;
    degrees[1] = object->angle[1] * 360.0 / 65536.0;
    degrees[2] = object->angle[2] * 360.0 / 65536.0;
}
