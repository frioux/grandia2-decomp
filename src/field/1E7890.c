#include "common.h"
#include "field_evtarea.h"
#include "field_light.h"

void EvtAreaGetPosMove(EvtArea *area, f32 *pos) {
    pos[0] = area->pos[0];
    pos[1] = area->pos[1];
    pos[2] = area->pos[2];
}

void EvtAreaMoveMove(EvtArea *area, f32 *move) {
    f32 x = move[0];
    f32 y = move[1];
    f32 z = move[2];

    area->move[0] = x;
    area->move[1] = y;
    area->pos[0] += x;
    area->pos[1] += y;
    area->move[2] = z;
    area->pos[2] += z;
}

void EvtAreaStopMove(EvtArea *area) {
    area->move[0] = 0.0f;
    area->move[1] = 0.0f;
    area->move[2] = 0.0f;
}

void func_001E7900(FieldLight *light, f32 x, f32 y, f32 z) {
    light->unk28[0] = x;
    light->unk28[1] = y;
    light->unk28[2] = z;
}
