/* The caption of a unit: what it is about to do, or the sheet of the one a
 * command is aimed at (src/battle/caption.c). */
#ifndef BTL_CAPTION_H
#define BTL_CAPTION_H

#include "common.h"
#include "btl_actor.h"
#include "btl_panel.h"

typedef struct {
    void *file;
    u32 attr;
    u32 address;
} CaptionTexName;

typedef struct {
    CaptionTexName *names;
    u32 count;
} CaptionTexList;

/* 0x10 up it is on screen, 0x20 closes it */
typedef struct {
    u32 state;
    s32 time;
    f32 slide;              /* +0x8 */
    s32 hidden;             /* +0xC: the skill's name is not told */
    Actor *actor;           /* +0x10 */
    CaptionTexName names[2];
    CaptionTexList list;    /* +0x2C */
    Panel panel;            /* +0x34 */
} Caption;

extern Caption *btlCaption;

/* the message over the fight (MessageShow) */
typedef struct {
    u32 state;              /* 0x10 up it is on screen, 0x20 closes it */
    s32 wait;
    s32 length;
    s32 width;
    s32 frames;             /* left to show; 0: until closed */
    CaptionTexName texture; /* +0x14: for a text too long for the shared one */
    CaptionTexList list;    /* +0x20: count is 0 until it is made */
    u8 text[0x2C];
    Panel box;              /* +0x54 */
} Message;

extern Message *gMessage;
extern CaptionTexList gMessageTextures;

#endif
