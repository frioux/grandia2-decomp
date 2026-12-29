#include "common.h"
#include "field_msg.h"
#include "field_text.h"
#include "slots.h"
#include "field_draw.h"

extern s32 gTextMapUseSide;
void TextMapSet(s32 x, s32 y, s32 width, s32 cell);

/* blanks the cells of the box in the text map and in the side map */
void TextBoxClear(TextRect *r) {
    s32 w = r->width;
    s32 h = r->height;
    s32 i;
    s32 j;

    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            TextMapSet(r->x + j, r->y + i, TEXT_STRIDE, 6);
        }
    }
    r->width = TEXT_STRIDE;
    r->height = 0x80;
    r->x = 0;
    r->y = 0;
    gTextMapUseSide = 1;
    for (i = 0; i < h; i++) {
        for (j = 0; j < 0x20; j++) {
            TextMapSet(j, i, 0x20, 6);
        }
    }
    gTextMapUseSide = 0;
    TextUploadRect(r);
}

typedef struct {
    s32 width;
    s32 height;
    s32 srcX;
    s32 srcY;
    s32 dstX;
    s32 dstY;
    s32 bufWidth;
} Transfer;

extern s32 gTextWork;
extern s32 gTextSideBitmap;
extern s32 gTextLineBitmap;
extern u16 gTextFlags;

s32 EvtScnrFlagGet(s32 flag);

#define njSetTextureFn ((s32 (*)(void *))*(s32 *)njSetTextureSlot)
#define texLoadPart ((s32 (*)(s32, s32, s32, Transfer *))*(s32 *)njReLoadRectangleTexturePartNumSlot)

/* Copies a part of the text bitmap, its width rounded up to 32 where the bitmap
 * has room, to the texture; while the message window is open the second bitmap too. */
void TextUploadRect(TextRect *rect) {
    Transfer t;
    s32 rest = rect->width % 32;

    if (rest != 0) {
        s32 width = rect->width + (32 - rest);

        if (width > rect->stride) {
            t.width = rect->width;
        } else {
            t.width = width;
        }
    } else {
        t.width = rect->width;
    }
    t.height = rect->height;
    t.srcX = rect->x;
    t.dstX = rect->x;
    t.srcY = rect->y;
    t.dstY = rect->y;
    t.bufWidth = rect->stride;
    njSetTextureFn(rect->texture);
    if (gTextFlags & 2) {
        texLoadPart(rect->page, gTextLineBitmap, NJD_TEXATTR_TYPE_MEMORY, &t);
    } else {
        texLoadPart(rect->page, gTextWork, NJD_TEXATTR_TYPE_MEMORY, &t);
    }
    if (gMsgWindow.state != WIN_CLOSED && !(gTextFlags & 2)) {
        t.width = 32;
        t.height = 72;
        t.srcX = 0;
        t.srcY = 0;
        t.dstX = 0;
        t.dstY = 0;
        t.bufWidth = 32;
        if (EvtScnrFlagGet(0x8DF)) {
            texLoadPart(rect->page + 2, gTextSideBitmap, NJD_TEXATTR_TYPE_MEMORY, &t);
        } else {
            texLoadPart(rect->page + 6, gTextSideBitmap, NJD_TEXATTR_TYPE_MEMORY, &t);
        }
    }
}
