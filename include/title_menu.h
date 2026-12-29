/* What the title screen's files share. */
#ifndef TITLE_MENU_H
#define TITLE_MENU_H

#include "common.h"

/* a controller, as the main executable reports it */
typedef struct {
    u8 unk0[8];
    s32 held;
    u8 unkC[4];
    u32 pressed;
} Pad;

/* the full-screen quad that fades the screen out and back */
typedef struct {
    s32 active;
    f32 alpha;  /* 0 clear to 1 covered */
    f32 depth;
    u32 color;
    f32 target;
    f32 step;   /* added to alpha each frame until it reaches the target */
} ScreenFade;

#endif
