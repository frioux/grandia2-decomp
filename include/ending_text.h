#ifndef ENDING_TEXT_H
#define ENDING_TEXT_H

#include "common.h"

/* a block of text being drawn into an image for the ending's captions */
typedef struct {
    void *image;
    s32 line;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 pitch;
    u8 *text;
} TextDraw;

#endif
