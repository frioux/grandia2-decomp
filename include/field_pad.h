/* The controller as the field reads it each frame. */
#ifndef FIELD_PAD_H
#define FIELD_PAD_H

#include "common.h"

/* the button bits of held, down and pressed (the Ninja library's layout) */
#define PAD_B 0x02
#define PAD_A 0x04
#define PAD_START 0x08
#define PAD_UP 0x10
#define PAD_DOWN 0x20
#define PAD_LEFT 0x40
#define PAD_RIGHT 0x80
#define PAD_Y 0x200
#define PAD_X 0x400
#define PAD_TRIGGER_R 0x10000
#define PAD_TRIGGER_L 0x20000

/* the Ninja library's PDS_PERIPHERAL */
typedef struct {
    u32 id;
    u32 support;
    u32 held;
    u32 off;         /* the buttons that are not held */
    u32 pressed;     /* went down this frame, or repeated */
    u32 released;
    u16 triggerR;    /* how hard the two shoulder buttons are pressed */
    u16 triggerL;
    s16 stickX;      /* the first stick */
    s16 stickY;
    s16 stick2X;
    s16 stick2Y;
    char *name;
    void *extend;
    u32 last;        /* held, a frame ago */
    void *info;
} FieldPad; /* 0x34 bytes */

extern FieldPad *gFieldPad;  /* port 1, read every frame by the main loop */
extern FieldPad *gFieldPad2; /* port 2, which works the debug menu */

#endif
