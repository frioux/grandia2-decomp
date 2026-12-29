/* The tutorial battles' lessons (src/battle/tutorial.c): a script that opens
 * a window of text, points at things and waits for the player. */
#ifndef BTL_TUTORIAL_H
#define BTL_TUTORIAL_H

#include "btl_files.h"
#include "btl_panel.h"

/* Tutorial.window */
#define TUTORIAL_HIDDEN 0
#define TUTORIAL_CLOSING 1
#define TUTORIAL_OPENING 2
#define TUTORIAL_OPEN 3

/* a part of the screen: its middle and half its size */
typedef struct {
    f32 x, y;
    f32 halfWidth, halfHeight;
} TutorialHole;

/* darkens the screen around a hole that moves and grows */
typedef struct {
    s32 kind;               /* 0: none, 1: opening out, 2: closing on `to` */
    s32 timer;
    f32 fromAlpha;
    TutorialHole to;
    f32 toAlpha;
    TutorialHole from;
} TutorialSpotlight;

typedef struct {
    u32 flags;              /* bit 0: shown, 1: below its point, 2: bobbing;
                             * 0x100: at the command wheel's choice */
    u8 unk4[4];
    f32 x, y;
} TutorialArrow;

typedef struct {
    u8 unk0[0xC];
} TutorialTexName;

typedef struct {
    s32 step;               /* +0x0: nothing runs while 0 */
    s32 closing;            /* +0x4: frames until the battle is left */
    s32 hold;               /* +0x8: 1 holds the units, 2 slows the battle */
    s32 width;              /* +0xC: of the line being written */
    s32 line;               /* +0x10 */
    u8 *script;             /* +0x14 */
    u8 *start;              /* +0x18 */
    s32 allowed;            /* +0x1C: the only command to take, 8 for any */
    s32 chosen;             /* +0x20 */
    s32 window;             /* +0x24 */
    f32 x, y;               /* +0x28 */
    s32 prompt;             /* +0x30: the cursor asking for a button */
    s32 delay;              /* +0x34: frames before the script goes on */
    TutorialTexName names[5];
    BtlTexList textures;    /* +0x74: three lines of text and two pictures */
    Panel panel;            /* +0x7C */
    TutorialSpotlight spotlight; /* +0xA8 */
    TutorialArrow arrow;    /* +0xD8 */
} Tutorial;

extern Tutorial *gTutorial;

#endif
