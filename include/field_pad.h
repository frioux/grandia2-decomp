/* The controller as the field reads it each frame. */
#ifndef FIELD_PAD_H
#define FIELD_PAD_H

#include "common.h"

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
