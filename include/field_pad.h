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

typedef struct {
    u8 pad0[8];
    u32 held;           /* +0x8 */
    u32 down;           /* +0xC */
    u32 pressed;        /* +0x10 went down this frame */
    u8 pad14[4];
    u16 buttons;        /* +0x18 */
    u16 buttonsPressed;
    s16 unk1C;
    s16 turn;
} FieldPad;

extern FieldPad *gFieldPad;  /* port 1, read every frame by the main loop */
extern FieldPad *gFieldPad2; /* port 2, which works the debug menu */

#endif
