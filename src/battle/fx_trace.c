/* The traces that weapons and other moving things leave in the air: strips
 * between two points of a unit, and tubes behind a point; and the debug menu's
 * page for their colours. */
#pragma oldas
#include "common.h"
#include "slots.h"
#include "btl_dbg.h"
#include "btl_files.h"
#include "btl_fx.h"
#include "btl_pad.h"
#include "btl_unit.h"

#define TRACE_STRIPS 16
#define TRAILS 16
#define TRACE_COLORS 64
#define COLORS_BLENDED 32   /* from here on the strips cover, before they shine */

/* the two edges of a strip in one frame */
typedef struct {
    NJS_VECTOR tip;
    NJS_VECTOR base;
} TraceEdge;

typedef struct {
    s32 head;               /* the newest edge; they go round */
    s32 length;
    TraceColors colors;     /* +0x8 */
    s32 count;              /* +0x10 */
    s32 full;
    s32 blended;            /* +0x18 */
    TraceEdge *edges;
} TraceStrip;

/* UnitTrace.where */
#define POINT_OF_NODE 0     /* at an offset from a node of the model */
#define POINT_OF_PART 1     /* at a part (UnitPartPosition) */
#define POINT_NONE 0xFF

/* the traces of a unit's two weapons, each with its tip and its base */
typedef struct {
    s32 steps;              /* edges recorded in a frame */
    NJS_VECTOR p;           /* +0x4: how the unit was in the last frame */
    s32 angle;              /* +0x10 */
    NJS_VECTOR scale;       /* +0x14 */
    f32 frame;              /* +0x20 */
    s32 strips[2];          /* +0x24: in fxTraceStrips, or -1 */
    s32 where[4];           /* +0x2C: POINT_... */
    TracePoint points[4];   /* +0x3C */
} UnitTrace;

typedef struct {
    NJS_VECTOR p;
    NJS_VECTOR direction;   /* +0xC: of the way there, length 1 */
} TrailSample;

/* a tube along the way of a point */
typedef struct {
    NJS_VECTOR *source;
    f32 *alpha;
    f32 ownAlpha;           /* +0x8: what `alpha` points to when nothing was given */
    TrailSample *samples;
    s32 head;               /* +0x10: the newest sample; they go round */
    s32 size;
    s32 count;              /* +0x18 */
    s32 sides;
    s32 radius;             /* +0x20 */
    s32 endRadius;
    TraceColors colors;     /* +0x28 */
} PointTrail;

extern TraceStrip *fxTraceStrips[TRACE_STRIPS];
extern UnitTrace *fxUnitTraces[BATTLE_UNITS];
extern PointTrail *pointTrails[TRAILS];
extern TraceColors fxTraceColors[TRACE_COLORS];

extern void BtlUnitCalcModelPoints(Actor *unit, void *points, s32 count);

void FxTraceRecordPoints(UnitTrace *trace, Actor *unit, s32 all);

void FxTraceColoursInit(void) {
    TraceStrip **strip;
    UnitTrace **trace;
    PointTrail **trail;
    TraceColors *colors;
    s32 i;
    s32 j;

    for (i = 0, strip = fxTraceStrips; i < TRACE_STRIPS; i++) {
        *strip++ = NULL;
    }
    for (i = 0, trace = fxUnitTraces; i < BATTLE_UNITS; i++) {
        *trace++ = NULL;
    }
    for (i = 0, trail = pointTrails; i < TRAILS; i++) {
        *trail++ = NULL;
    }
    fxTraceColors[0].from.all = 0xFFC0C0FF;
    fxTraceColors[0].to.all = 0x000000C0;
    fxTraceColors[1].from.all = 0xFFFFE614;
    fxTraceColors[1].to.all = 0x00FF0000;
    fxTraceColors[2].from.all = 0xFF75E6BA;
    fxTraceColors[2].to.all = 0x00004A00;
    fxTraceColors[3].from.all = 0xFFE0D49C;
    fxTraceColors[3].to.all = 0x0091826B;
    fxTraceColors[4].from.all = 0xFFFFFF80;
    fxTraceColors[4].to.all = 0x00E6CF00;
    fxTraceColors[5].from.all = 0xFF82FFFF;
    fxTraceColors[5].to.all = 0x001917FF;
    fxTraceColors[6].from.all = 0xFFFFBAFF;
    fxTraceColors[6].to.all = 0x007547FF;
    for (j = 7; j < TRACE_COLORS; j++) {
        fxTraceColors[j].from.all = fxTraceColors[0].from.all;
        fxTraceColors[j].to.all = fxTraceColors[0].to.all;
    }
    fxTraceColors[31].from.all = 0xFFFF0000;
    fxTraceColors[31].to.all = 0;
}

/* Makes a strip of `length` edges and gives its number, or -1. */
s32 FxTraceStripAlloc(s32 length) {
    TraceStrip *strip;
    s32 i;

    for (i = 0; i < TRACE_STRIPS && fxTraceStrips[i] != NULL; i++) {
    }
    if (i >= TRACE_STRIPS) {
        return -1;
    }
    fxTraceStrips[i] = strip = BattleAlloc(sizeof(TraceStrip));
    strip->length = length;
    strip->count = 0;
    strip->full = 0;
    strip->head = 0;
    strip->blended = 0;
    strip->colors.from = fxTraceColors[0].from;
    strip->colors.to = fxTraceColors[0].to;
    strip->edges = BattleAlloc(length * sizeof(TraceEdge));
    return i;
}

void FxTraceStripFree(s32 index) {
    if (index >= 0) {
        if (fxTraceStrips[index] != NULL) {
            BattleFree(fxTraceStrips[index]->edges);
            BattleFree(fxTraceStrips[index]);
            fxTraceStrips[index] = NULL;
        }
    }
}

/* Lets one of a unit's two weapons leave a trace between two points: a point's
 * `node` is a part's number, or a node's when it is above 0xFFFF or `steps` is
 * more than 1. */
void FxTraceStart(Actor *unit, s32 weapon, TracePoint *points, s32 length, s32 steps) {
    UnitTrace *trace = fxUnitTraces[unit->index];
    s32 i;

    if (trace == NULL) {
        trace = fxUnitTraces[unit->index] = BattleAlloc(sizeof(UnitTrace));
        trace->strips[0] = trace->strips[1] = -1;
        trace->where[0] = trace->where[1] = trace->where[2] = trace->where[3] = POINT_NONE;
        trace->steps = steps;
        trace->p = unit->position;
        trace->angle = unit->angle;
        trace->scale = unit->scale;
        trace->frame = unit->frame;
    }
    if (trace->strips[weapon] < 0) {
        trace->strips[weapon] = FxTraceStripAlloc(length * steps);
    }
    weapon *= 2;
    for (i = 0; i < 2; i++) {
        if (points->node > 0xFFFF || steps >= 2) {
            points->node &= 0xFFFF;
            trace->where[weapon + i] = POINT_OF_NODE;
        } else {
            trace->where[weapon + i] = POINT_OF_PART;
        }
        trace->points[weapon + i] = *points;
        points++;
    }
}

void FxTraceStop(s32 unit) {
    UnitTrace *trace = fxUnitTraces[unit];

    if (trace != NULL) {
        FxTraceStripFree(trace->strips[0]);
        FxTraceStripFree(trace->strips[1]);
        BattleFree(fxUnitTraces[unit]);
        fxUnitTraces[unit] = NULL;
    }
}

/* Records the edges since the last frame, posing the unit in between for all
 * but the last. */
void FxTraceUnitUpdate(UnitTrace *trace, Actor *unit) {
    NJS_VECTOR p;
    NJS_VECTOR scale;
    s32 angle;
    f32 frame;
    f32 part;
    s32 i;
    s32 turn;

    if (trace->steps == 1) {
        FxTraceRecordPoints(trace, unit, 1);
        return;
    }
    p = unit->position;
    angle = unit->angle;
    frame = unit->frame;
    scale = unit->scale;
    for (i = 1; i < trace->steps; i++) {
        part = (f32)i / (f32)trace->steps;
        unit->position.x = (p.x - trace->p.x) * part + trace->p.x;
        unit->position.y = (p.y - trace->p.y) * part + trace->p.y;
        unit->position.z = (p.z - trace->p.z) * part + trace->p.z;
        turn = (angle & 0xFFFF) - (trace->angle & 0xFFFF);
        if (turn > 0x8000) {
            turn -= 0x10000;
        } else if (turn < -0x8000) {
            turn += 0x10000;
        }
        unit->angle = (f32)turn * part + (f32)trace->angle;
        unit->scale.x = (scale.x - trace->scale.x) * part + trace->scale.x;
        unit->scale.y = (scale.y - trace->scale.y) * part + trace->scale.y;
        unit->scale.z = (scale.z - trace->scale.z) * part + trace->scale.z;
        if (trace->frame <= frame) {
            unit->frame = (frame - trace->frame) * part + trace->frame;
        } else {
            /* another motion has begun */
            unit->frame = part * 0.5f + trace->frame;
            if ((f32)unit->motion->frames - 1.0f < unit->frame) {
                unit->frame = (f32)unit->motion->frames - 1.0f;
            }
        }
        FxTraceRecordPoints(trace, unit, 0);
    }
    unit->position = p;
    trace->p = unit->position;
    unit->angle = angle;
    trace->angle = angle;
    unit->scale = scale;
    trace->scale = unit->scale;
    unit->frame = frame;
    trace->frame = frame;
    FxTraceRecordPoints(trace, unit, 1);
}

/* Adds an edge to each strip, from where the points are now; without `all`
 * the parts are taken from the nodes too. */
void FxTraceRecordPoints(UnitTrace *trace, Actor *unit, s32 all) {
    s32 nodes[4];           /* the points of nodes, in the order of the nodes */
    s32 parts[4];
    NJS_VECTOR places[4];
    TracePoint moved[4];
    TraceStrip *strip;
    s32 partCount;
    s32 nodeCount;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 side;

    partCount = 0;
    nodeCount = 0;
    if (all == 0) {
        for (k = 0; k < 4; k++) {
            if (trace->where[k] < 2) {
                for (j = nodeCount; j > 0; j--) {
                    if (trace->points[k].node >= trace->points[nodes[j - 1]].node) {
                        break;
                    }
                    nodes[j] = nodes[j - 1];
                }
                nodes[j] = k;
                nodeCount++;
            }
        }
    } else {
        for (k = 0; k < 4; k++) {
            switch (trace->where[k]) {
            case POINT_OF_NODE:
                for (j = nodeCount; j > 0; j--) {
                    if (trace->points[k].node >= trace->points[nodes[j - 1]].node) {
                        break;
                    }
                    nodes[j] = nodes[j - 1];
                }
                nodes[j] = k;
                nodeCount++;
                break;
            case POINT_OF_PART:
                parts[partCount] = k;
                partCount++;
                break;
            }
        }
    }
    if (nodeCount > 0) {
        for (i = 0; i < nodeCount; i++) {
            moved[i] = trace->points[nodes[i]];
        }
        BtlUnitCalcModelPoints(unit, moved, nodeCount);
        for (i = 0; i < nodeCount; i++) {
            places[nodes[i]] = moved[i].offset;
        }
    }
    if (partCount > 0) {
        for (l = 0; l < partCount; l++) {
            places[parts[l]] = UnitPartPosition(unit->index, trace->points[parts[l]].node)->p;
        }
    }
    for (side = 0; side < 2; side++) {
        if (trace->strips[side] >= 0) {
            strip = fxTraceStrips[trace->strips[side]];
            if (++strip->head >= strip->length) {
                strip->head = 0;
            }
            if (!strip->full) {
                if (++strip->count >= strip->length) {
                    strip->full = 1;
                }
            }
            strip->edges[strip->head].tip = places[side * 2 + 1];
            strip->edges[strip->head].base = places[side * 2];
        }
    }
}

void FxTraceSetColors(s32 unit, s32 weapon, u32 from, u32 to) {
    UnitTrace *trace = fxUnitTraces[unit];

    if (trace != NULL && trace->strips[weapon] >= 0) {
        TraceStrip *strip = fxTraceStrips[trace->strips[weapon]];

        strip->colors.from.all = from;
        strip->colors.to.all = to;
    }
}

void FxTraceSetColorKind(s32 unit, s32 weapon, s32 kind) {
    UnitTrace *trace = fxUnitTraces[unit];

    if (trace != NULL && trace->strips[weapon] >= 0) {
        TraceStrip *strip = fxTraceStrips[trace->strips[weapon]];

        strip->colors.from.all = fxTraceColors[kind].from.all;
        strip->colors.to.all = fxTraceColors[kind].to.all;
        if (kind < COLORS_BLENDED) {
            strip->blended = 0;
        } else {
            strip->blended = 1;
        }
    }
}

/* Moves a point of a trace to a node's offset; here `node` is the point's
 * number. */
void FxTraceSetPoint(s32 unit, TracePoint *point) {
    UnitTrace *trace = fxUnitTraces[unit];

    if (trace != NULL) {
        trace->where[point->node] = POINT_OF_NODE;
        trace->points[point->node].offset = point->offset;
    }
}

#define MIX(from, to, part, rest) ((from) * (part) + (to) * (rest))

/* Copies an edge into two corners, the base drawn in towards the tip, and goes
 * to the edge before it. */
#define PUT_EDGE(to, from)                                             \
    {                                                               \
        f32 narrow;                                                    \
        *to++ = *from++;                                               \
        *to++ = *from++;                                               \
        *to++ = *from++;                                               \
        to++;                                                          \
        narrow = (1.0f - (f32)i / (f32)(trace->count - 1)) * 0.5f;     \
        *to++ = from[0] + (from[-3] - from[0]) * narrow;               \
        from++;                                                        \
        *to++ = from[0] + (from[-3] - from[0]) * narrow;               \
        from++;                                                        \
        *to++ = from[0] + (from[-3] - from[0]) * narrow;               \
        from -= 11;                                                    \
        to++;                                                          \
    }

/* Draws a strip, fading and narrowing with age. */
void FxTraceStripDraw(TraceStrip *trace) {
    BtlColorVertex *strip;
    BtlColorVertex *vertex;
    FxColor *tip;
    FxColor *base;
    f32 *to;
    f32 *from;
    f32 part;
    f32 rest;
    s32 k;
    s32 i;
    s32 index;

    if (trace->count < 2) {
        return;
    }
    strip = BattleAlloc(trace->count * (2 * sizeof(BtlColorVertex)));
    vertex = strip;
    for (k = trace->count - 1; k >= 0; k--) {
        part = (f32)k / (f32)(trace->count - 1);
        rest = 1.0f - part;
        tip = (FxColor *)&vertex[0].color;
        base = (FxColor *)&vertex[1].color;
        tip->c.a = trace->colors.from.c.a * part + trace->colors.to.c.a * rest;
        tip->c.r = trace->colors.from.c.r * part + trace->colors.to.c.r * rest;
        tip->c.g = trace->colors.from.c.g * part + trace->colors.to.c.g * rest;
        tip->c.b = trace->colors.from.c.b * part + trace->colors.to.c.b * rest;
        part *= part;
        rest = 1.0f - part;
        base->c.a = trace->colors.from.c.a * part + trace->colors.to.c.a * rest;
        base->c.r = trace->colors.from.c.r * part + trace->colors.to.c.r * rest;
        base->c.g = trace->colors.from.c.g * part + trace->colors.to.c.g * rest;
        base->c.b = trace->colors.from.c.b * part + trace->colors.to.c.b * rest;
        vertex += 2;
    }
    index = trace->head;
    i = trace->count - 1;
    to = &strip->x;
    from = &trace->edges[index].tip.x;
    while (i >= 0 && index >= 0) {
        PUT_EDGE(to, from)
        i--;
        index--;
    }
    from = &trace->edges[trace->length - 1].tip.x;
    while (i >= 0) {
        PUT_EDGE(to, from)
        i--;
    }
    njDrawPolygon3DExSetData(strip, trace->count * 2);
    BattleFree(strip);
}

/* Makes a trail behind a point and gives its number, or -1. */
s32 FxTrailCreate(NJS_VECTOR *source, f32 *alpha, s32 count, s32 sides, f32 radius, f32 endRadius) {
    PointTrail *trail;
    TrailSample *sample;
    s32 slot;
    s32 i;

    for (slot = 0; slot < TRAILS && pointTrails[slot] != NULL; slot++) {
    }
    if (slot >= TRAILS) {
        return -1;
    }
    trail = BattleAlloc(sizeof(PointTrail));
    trail->source = source;
    pointTrails[slot] = trail;
    if (alpha == NULL) {
        trail->alpha = &trail->ownAlpha;
        trail->ownAlpha = 1.0f;
    } else {
        trail->alpha = alpha;
    }
    trail->radius = radius;
    trail->endRadius = endRadius;
    trail->sides = sides;
    trail->head = 0;
    trail->count = count;
    trail->size = count;
    trail->colors.from.all = 0xFFC0C0FF;
    trail->colors.to.all = 0x000000C0;
    trail->samples = sample = BattleAlloc(count * sizeof(TrailSample));
    for (i = count; i > 0; i--, sample++) {
        sample->p = *source;
        sample->direction.x = 0.0f;
        sample->direction.y = 0.0f;
        sample->direction.z = 1.0f;
    }
    return slot;
}

void PointTrailFree(s32 index) {
    if (index >= 0) {
        if (pointTrails[index] != NULL) {
            BattleFree(pointTrails[index]->samples);
            BattleFree(pointTrails[index]);
            pointTrails[index] = NULL;
        }
    }
}

void PointTrailSetColors(s32 index, u32 from, u32 to) {
    if (index >= 0 && pointTrails[index] != NULL) {
        pointTrails[index]->colors.from.all = from;
        pointTrails[index]->colors.to.all = to;
    }
}

/* the samples, read again for each use (matching quirk) */
#define SAMPLES(trail) (*(TrailSample *volatile *)&(trail)->samples)

/* Takes one more sample of each trail. */
void PointTrailsUpdate(void) {
    PointTrail *trail;
    NJS_VECTOR *direction;
    f32 *from;
    f32 *to;
    f32 x, y, z;
    s32 i;

    for (i = 0; i < TRAILS; i++) {
        trail = pointTrails[i];
        if (trail != NULL) {
            from = &SAMPLES(trail)[trail->head].p.x;
            x = -*from++;
            y = -*from++;
            z = -*from;
            if (++trail->head >= trail->size) {
                trail->head = 0;
            }
            SAMPLES(trail)[trail->head].p = *trail->source;
            to = &trail->source->x;
            x += *to++;
            y += *to++;
            z += *to;
            direction = &SAMPLES(trail)[trail->head].direction;
            to = &direction->x;
            *to++ = x;
            *to++ = y;
            *to = z;
            njUnitVector(direction);
        }
    }
}

/* Adds a sample's place to a point. */
#define ADD_POINT(to, from) \
    *to++ += *from++;       \
    *to++ += *from++;       \
    *to++ += *from++

/* a sample, its address found as a number (matching quirk) */
#define SAMPLE(trail, n) ((TrailSample *)((n) * sizeof(TrailSample) + (s32)(trail)->samples))

/* matching quirks: the types of these two slots */
#define POP_MATRIX ((s32 (*)(void))*(s32 *)njPopMatrixExSlot)
#define ROTATE_Y ((void (*)(s32, s32))*(s32 *)njRotateYSlot)

/* Draws the trails: a tube through each one's samples, thinning and fading with
 * age. */
void PointTrailsDraw(void) {
    NJS_VECTOR first;
    NJS_VECTOR ring;
    s32 yaw;
    s32 flip;               /* half a turn while the way goes backwards */
    s32 i;
    s32 j;
    s32 side;
    s32 k;
    s32 index;
    PointTrail *trail;
    BtlColorVertex *strip;
    BtlColorVertex *vertex;
    BtlColorVertex *start;
    s32 place;
    TrailSample *sample;
    FxColor newest;
    FxColor color;
    f32 part;
    f32 radius;
    s32 angle;
    s32 sides;              /* matching quirk */
    TrailSample *samples;
    f32 *to;
    f32 *startTo;
    f32 *from;
    f32 *startFrom;

    for (i = 0; i < TRAILS; i++) {
        trail = pointTrails[i];
        if (trail == NULL) {
            continue;
        }
        yaw = 0;
        flip = 0;
        strip = BattleAlloc((trail->sides + 1) * (2 * sizeof(BtlColorVertex)));
        njPushMatrixEx();
        njUnitMatrix(0);
        sample = SAMPLE(trail, trail->head);
        if (njSqrt(sample->direction.x * sample->direction.x + sample->direction.z * sample->direction.z) >= 1.0f) {
            sample = SAMPLE(trail, trail->head);
            yaw = ANGLE(sample->direction.x, sample->direction.z);
        }
        ROTATE_Y(0, yaw);
        njRotateX(0, acosf(trail->samples[trail->head].direction.y) * 65536.0 / 6.283184);
        newest = trail->colors.from;
        newest.c.a = newest.c.a * *trail->alpha;
        first.y = 0.0f;
        for (side = sides = trail->sides; side >= 0; side--) {
            first.x = (f32)trail->radius * njSin((side << 16) / trail->sides);
            first.z = (f32)trail->radius * njCos((side << 16) / trail->sides);
            start = &strip[side * 2];
            njCalcPoint(0, &first.x, &start->x);
            startFrom = &trail->samples[trail->head].p.x;
            startTo = &start->x;
            start->color = newest.all;
            ADD_POINT(startTo, startFrom);
        }
        POP_MATRIX();
        for (k = 1; k < trail->count; k++) {
            njPushMatrixEx();
            njUnitMatrix(0);
            index = trail->head - k;
            if (index < 0) {
                index += trail->size;
            }
            sample = SAMPLE(trail, index);
            if (njSqrt(sample->direction.x * sample->direction.x + sample->direction.z * sample->direction.z) >= 1.0f) {
                s32 turn = ANGLE(trail->samples[index].direction.x, trail->samples[index].direction.z);

                if (((turn - yaw + 0x4000) & 0xFFFF) > 0x7FFF) {
                    flip ^= 0x8000;
                }
                yaw = turn;
            }
            ROTATE_Y(0, yaw);
            njRotateX(0, acosf(trail->samples[index].direction.y) * 65536.0 / 6.283184);
            part = (f32)k / (f32)(trail->count - 1);
            color.c.a = ((trail->colors.to.c.a - trail->colors.from.c.a) * part + trail->colors.from.c.a) * *trail->alpha;
            color.c.r = (trail->colors.to.c.r - trail->colors.from.c.r) * part + trail->colors.from.c.r;
            color.c.g = (trail->colors.to.c.g - trail->colors.from.c.g) * part + trail->colors.from.c.g;
            color.c.b = (trail->colors.to.c.b - trail->colors.from.c.b) * part + trail->colors.from.c.b;
            radius = (trail->endRadius - trail->radius) * part + trail->radius;
            ring.y = 0.0f;
            for (j = trail->sides; j >= 0; j--) {
                angle = (j << 16) / trail->sides;
                ring.x = radius * njSin(angle + flip);
                angle = (j << 16) / trail->sides;
                ring.z = radius * njCos(angle + flip);
                /* the ring before is at the other places */
                vertex = &strip[j * 2] + (k & 1);
                njCalcPoint(0, &ring.x, &vertex->x);
                samples = trail->samples;
                place = trail->head - k;
                from = place >= 0 ? &samples[place].p.x : &samples[place + trail->size].p.x;
                to = &vertex->x;
                vertex->color = color.all;
                ADD_POINT(to, from);
            }
            POP_MATRIX();
            njDrawPolygon3DExSetData(strip, (trail->sides + 1) * 2);
        }
        BattleFree(strip);
    }
}

void FxTraceUpdate(void) {
    Actor *unit;
    UnitTrace **trace;
    s32 i;

    for (i = 0, trace = fxUnitTraces, unit = btlUnits; i < BATTLE_UNITS; i++, trace++, unit++) {
        if (unit->life >= UNIT_DOWN && *trace != NULL) {
            FxTraceUnitUpdate(*trace, unit);
        }
    }
    PointTrailsUpdate();
}

void FxTraceDraw(void) {
    TraceStrip **strip = fxTraceStrips;
    s32 i;

    for (i = 0; i < TRACE_STRIPS; i++, strip++) {
        if (*strip != NULL) {
            if (!(*strip)->blended) {
                njColorBlendingMode(0, 8);
                njColorBlendingMode(1, 10);
            } else {
                njColorBlendingMode(0, 8);
                njColorBlendingMode(1, 6);
            }
            njDrawPolygon3DExStart(1);
            FxTraceStripDraw(*strip);
            njDrawPolygon3DExEnd();
        }
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njDrawPolygon3DExStart(1);
    PointTrailsDraw();
    njDrawPolygon3DExEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}

/* The debug menu's page for the colours of traces. */
void DbgBtlTraceColorPage(void) {
    f32 step;

    if (btlPads[1].pressed & PAD_UP) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 8;
        }
    } else if (btlPads[1].pressed & PAD_DOWN) {
        if (++btlDebugCursor >= 9) {
            btlDebugCursor = 0;
        }
    } else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
        step = 1.0f;
        if (btlPads[1].held & PAD_A) {
            step = 16.0f;
        }
        if (btlPads[1].pressed & PAD_LEFT) {
            step = -step;
        }
        switch (btlDebugCursor) {
        case 0:
            if (step < 0.0f) {
                if (--btlDebugUnit < 0) {
                    btlDebugUnit = TRACE_COLORS - 1;
                }
            } else {
                if (++btlDebugUnit >= TRACE_COLORS) {
                    btlDebugUnit = 0;
                }
            }
            break;
        case 1:
            fxTraceColors[btlDebugUnit].from.c.a += (s32)step;
            break;
        case 2:
            fxTraceColors[btlDebugUnit].from.c.r += (s32)step;
            break;
        case 3:
            fxTraceColors[btlDebugUnit].from.c.g += (s32)step;
            break;
        case 4:
            fxTraceColors[btlDebugUnit].from.c.b += (s32)step;
            break;
        case 5:
            fxTraceColors[btlDebugUnit].to.c.a += (s32)step;
            break;
        case 6:
            fxTraceColors[btlDebugUnit].to.c.r += (s32)step;
            break;
        case 7:
            fxTraceColors[btlDebugUnit].to.c.g += (s32)step;
            break;
        case 8:
            fxTraceColors[btlDebugUnit].to.c.b += (s32)step;
            break;
        }
    }
    njPrint(0x10007, STR_00167EB0);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    njPrint(0x30009, STR_00167EB8, btlDebugUnit);
    njPrint(0x3000A, STR_00167EC0);
    njPrint(0x9000B, STR_00167ED0);
    njPrint(0x9000C, STR_00167ED8);
    njPrint(0x9000D, STR_00167EE0);
    njPrint(0x3000E, STR_00167EE8);
    njPrint(0x9000F, STR_00167ED0);
    njPrint(0x90010, STR_00167ED8);
    njPrint(0x90011, STR_00167EE0);
    njPrintH(0xE000A, fxTraceColors[btlDebugUnit].from.c.a, 2);
    njPrintH(0xE000B, fxTraceColors[btlDebugUnit].from.c.r, 2);
    njPrintH(0xE000C, fxTraceColors[btlDebugUnit].from.c.g, 2);
    njPrintH(0xE000D, fxTraceColors[btlDebugUnit].from.c.b, 2);
    njPrintH(0xE000E, fxTraceColors[btlDebugUnit].to.c.a, 2);
    njPrintH(0xE000F, fxTraceColors[btlDebugUnit].to.c.r, 2);
    njPrintH(0xE0010, fxTraceColors[btlDebugUnit].to.c.g, 2);
    njPrintH(0xE0011, fxTraceColors[btlDebugUnit].to.c.b, 2);
}
