/*
 * The request the field's text drawing takes (TextRenderSjisString and its
 * neighbours): where to draw, in which texture, and the text. Names are
 * inferred from the callers.
 */
#ifndef FIELD_TEXT_H
#define FIELD_TEXT_H

#include "common.h"

typedef struct {
    void *texture; /* address of the file slot that holds it */
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 stride; /* 0x200 */
    void *text;
} TextRender;

#endif
