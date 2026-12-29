/*
 * Parts of a model that a motion shows and hides, such as what a character
 * takes in each hand.
 */
#ifndef FIELD_MOTION_H
#define FIELD_MOTION_H

#include "common.h"

typedef struct {
    u16 frame; /* 0xFFFF ends the list */
    u8 flags;  /* bit 0: hide the part; with any other bit set, nothing */
    u8 second; /* the part is of the second model */
    u8 part;
    u8 pad5;
} PartEvent;

void ChrModelSetPartVisible(void *model, s32 part, s32 show);
void MotionPartEventsRun(PartEvent *event, f32 frame, void *first, void *second);

#endif
