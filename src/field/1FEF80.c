#include "common.h"
#include "field_obj.h"

void ChrObjSetFlagsMapLoad(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->flags |= mask;
    } else {
        node->flags &= ~mask;
    }
}

void ChrObjSetFlags2MapLoad(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->motion |= mask;
    } else {
        node->motion &= ~mask;
    }
}
