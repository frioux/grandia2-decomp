/* The screen wipes between scenes (src/field/wipe.c). */
#ifndef FIELD_WIPE_H
#define FIELD_WIPE_H

#include "common.h"

/* the wipe in progress */
typedef struct {
    s8 active;
    s8 type;  /* WIPE_* */
    s8 dir;   /* the side it comes from, 0 to 3 for the diagonal, else 0 or 1 */
    s8 in;    /* bit 0: the black leaves the screen, else it covers it */
    s8 state; /* WIPE_DONE */
    s8 step;  /* frames so far */
} GphWipe;

#define WIPE_SLIDE      0
#define WIPE_DIAGONAL   1
#define WIPE_BARS       2 /* from the top and the bottom */
#define WIPE_SHATTER    3 /* not drawn: WipeUpdate has no case for it */
#define WIPE_SIDES      4 /* from the left and the right, fading as they go */
#define WIPE_SLIDE_2    5 /* the same as WIPE_SLIDE */
#define WIPE_SLIDE_FAST 6

#define WIPE_DONE 2

extern s32 GphWipeStart(s32 type, s32 dir, s32 in);
extern void GphWipeStop(); /* the occasion passes it something */
extern GphWipe *WipeGet(void);
extern void WipeUpdate(void);

#endif
