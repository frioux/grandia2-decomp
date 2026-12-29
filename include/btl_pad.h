/* The controllers as the battle reads them each frame. */
#ifndef BTL_PAD_H
#define BTL_PAD_H

#include "common.h"

/* the buttons in held, pressed and released (the Ninja library's layout) */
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
    u32 unk0[2];
    u32 held;               /* +0x8 */
    u32 unkC;
    u32 pressed;            /* +0x10: went down this frame */
    u32 released;
    u32 unk18;
    s16 stickX;             /* +0x1C */
    s16 stickY;
    u32 unk20[5];
} BtlPad;

extern BtlPad btlPads[2];       /* port 2 works the debug menu */
extern u32 btlPadPressed;       /* btlPads[0].pressed */
extern u32 btlDebugPadPressed;  /* btlPads[1].pressed */

#endif
