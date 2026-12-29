#include "common.h"
#include "field_evtarea.h"

extern s32 occsTable;
extern s32 gOccsBufferBase;
extern s32 gOccsBufferTop;
extern s32 gOccsBufferEnd;

void EvtAreaGetPosOccs(EvtArea *area, f32 *pos) {
    pos[0] = area->pos[0];
    pos[1] = area->pos[1];
    pos[2] = area->pos[2];
}

void EvtAreaMoveOccs(EvtArea *area, f32 *move) {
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

void EvtAreaClearMoveOccs(EvtArea *area) {
    area->move[0] = 0.0f;
    area->move[1] = 0.0f;
    area->move[2] = 0.0f;
}

s32 OccsInit(s32 arg0) {
    gOccsBufferBase = arg0;
    occsTable = arg0;
    gOccsBufferTop = arg0;
    gOccsBufferEnd = arg0 + 0x9800;
    return arg0 + 0x9800;
}
