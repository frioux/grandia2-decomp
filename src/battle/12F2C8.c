#include "common.h"

typedef union {
    u32 all;
    u8 b[4];
} FxColour;

typedef struct {
    FxColour colour;
    FxColour value;
} FxColourPair;

typedef struct {
    f32 a[3];
    f32 b[3];
} TraceEdge;

typedef struct {
    s32 pos;
    s32 length;
    FxColourPair colours;
    s32 count;
    s32 full;
    s32 unk18;
    TraceEdge *edges;
} TraceStrip;

extern TraceStrip *fxTraceStrips[16];
extern FxColourPair fxTraceColors[];
extern void *BattleAlloc(s32 size);

/* Makes a trail of `length` edges in a free place of the table. */
s32 FxTraceStripAlloc(s32 length) {
    s32 i;
    TraceStrip *strip;
    s32 n;

    for (i = 0; i < 16 && fxTraceStrips[i] != 0; i++) {
    }
    if (i >= 16) {
        return -1;
    }
    strip = BattleAlloc(sizeof(TraceStrip));
    fxTraceStrips[i] = strip;
    n = sizeof(TraceEdge);
    strip->length = length;
    strip->count = 0;
    strip->full = 0;
    strip->pos = 0;
    strip->unk18 = 0;
    strip->colours.colour = fxTraceColors[0].colour;
    strip->colours.value = fxTraceColors[0].value;
    strip->edges = BattleAlloc(length * sizeof(TraceEdge));
    return i;
}
