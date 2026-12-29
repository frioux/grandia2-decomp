/* The logo program's black overlay. */
#ifndef FADE_H
#define FADE_H

#include "common.h"

#define FADE_IN 1     /* the overlay clears */
#define FADE_OUT 2    /* it covers the screen again */
#define FADE_BLACK -1 /* it covers at once */

void FadeStart(s8 mode, f32 step);
s32 FadeUpdate(void);

#endif
