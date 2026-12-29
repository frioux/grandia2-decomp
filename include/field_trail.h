/* The trail of places the party's leader has been, which the others follow
 * (src/field/chr_trail.c). */
#ifndef FIELD_TRAIL_H
#define FIELD_TRAIL_H

#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} TrailPos;

typedef struct {
    TrailPos pos;
    s32 floor;              /* what the leader stood on there */
    f32 length;             /* from the point before, on the ground */
} TrailPoint;

/* a ring, newest at `head`; going back in time goes up */
typedef struct {
    s32 head;
    u32 count;
    TrailPoint points[1];
} ChrTrail;

void ChrTrailReset(ChrTrail *trail, s32 count);
TrailPoint *ChrTrailGet(ChrTrail *trail, s32 back);
f32 ChrTrailSumDist(ChrTrail *trail, s32 from, s32 to);
void ChrTrailPush(ChrTrail *trail, TrailPos *pos, s32 floor);
void ChrTrailFill(ChrTrail *trail, TrailPos *pos, s32 floor);
void PartyTrailRefill(void);

#endif
