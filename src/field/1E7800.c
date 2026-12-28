#include "common.h"
#include "field_obj.h"
#include "field_evtarea.h"

void Node2SetFlagsMove(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->flags |= mask;
    } else {
        node->flags &= ~mask;
    }
}

void Node2SetMotionFlagsMove(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->motion |= mask;
    } else {
        node->motion &= ~mask;
    }
}

/* Moves the area there and keeps the step it took. */
void EvtAreaSetPosMove(EvtArea *area, f32 *pos) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];

    f32 dx = x - area->pos[0];
    f32 dy = y - area->pos[1];
    f32 dz = z - area->pos[2];

    area->pos[0] = x;
    area->pos[1] = y;
    area->pos[2] = z;
    area->move[0] = dx;
    area->move[1] = dy;
    area->move[2] = dz;
}
