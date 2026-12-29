#include "common.h"
#include "ninja.h"
#pragma nosched

extern void UnitHiddenNodeSet(s32, NJS_OBJECT *);

void ModelTreeApplyAll(s32 arg0, NJS_OBJECT *node) {
    NJS_OBJECT *other;

    do {
        UnitHiddenNodeSet(arg0, node);
        other = node->child;
        if (other != 0) {
            ModelTreeApplyAll(arg0, other);
        }
        other = node->sibling;
        node = other;
    } while (other != 0);
}
