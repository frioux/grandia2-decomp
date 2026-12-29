/* How a unit in battle starts a motion. */
#ifndef BTL_MOTION_H
#define BTL_MOTION_H

#include "common.h"

/* the head of an NJS_MOTION */
typedef struct {
    void *model;
    u32 frames;
} Motion;

/* Play `model_motion` from frame `start`, over and over; `list` has its timed
 * events. To play it once, set `last` to `end` and `nextEvents` to NULL.
 * The unit's struct has, from +0x28: motion, shape, events, nextEvents, frame,
 * speed, last, end. */
#define SET_MOTION(unit, model_motion, list, start) \
    (unit)->motion = model_motion; \
    (unit)->events = (unit)->nextEvents = list; \
    (unit)->frame = (unit)->last = start; \
    (unit)->end = (f32)(unit)->motion->frames - 1.0f

/* The same with a shape motion beside it (party members have one of each). */
#define SET_MOTION_SHAPE(unit, model_motion, shape_motion, list, start) \
    (unit)->motion = model_motion; \
    (unit)->shape = shape_motion; \
    (unit)->events = (unit)->nextEvents = list; \
    (unit)->frame = (unit)->last = start; \
    (unit)->end = (f32)(unit)->motion->frames - 1.0f

#endif
