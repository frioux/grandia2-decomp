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
    s32 stride; /* TEXT_STRIDE */
    void *text;
} TextRender;

/* A part of the text bitmap and the texture it goes to; TextRender without the
 * text. */
typedef struct {
    void *texture;
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 stride;
} TextRect;

#define TEXT_STRIDE 0x200

void TextUploadRect(TextRect *rect);
void TextRenderString(TextRender *render, s32 length);
void TextRenderSjisString(TextRender *render, s32 length);
void TextRenderProportionalString(TextRender *render, s32 length);

#endif
