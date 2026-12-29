#include "common.h"
#include "field_msg.h"

/* Which frame a box kind uses and where it goes. */
typedef struct {
    u8 box;
    u8 left, top, right, bottom;
} BoxPlace;

typedef struct {
    BoxPlace kind[7];
} BoxPlaces;

extern BoxPlaces gMsgBoxPlaces;

/* Cells a line of `lines` half-height lines takes. */
static inline s32 lineCells(u16 lines) {
    return ((lines * 0x18) >> 4) + (lines & 1) + 1;
}

/* Sets up the frame of a box of `type` and writes its cells through the pointers. */
void MsgBoxSetup(u8 type, u8 *left, u8 *top, u8 *right, u8 *bottom, u16 lines, u16 width, u8 *kind) {
    BoxPlaces places = gMsgBoxPlaces;
    u32 cells;
    u8 box = places.kind[type].box;
    MsgBox *b = &gBoxes[box];
    u8 x;
    u8 y;

    b->kind = type;
    b->flags = BOX_OPENING;
    b->left = x = places.kind[type].left;
    b->top = y = places.kind[type].top;
    b->right = places.kind[type].right;
    b->bottom = places.kind[type].bottom;
    if (type == 2) {
        cells = width >> 4;
        if (width & 0xF) {
            cells++;
        }
        b->right = x + cells + 3;
        b->bottom = y + lineCells(lines);
    }
    if (type == 3) {
        b->left = b->right - (width >> 4);
        if (width & 0xF) {
            b->left--;
        }
        b->left--;
        b->bottom = b->top + lineCells(lines);
    }
    if (type == 4 || type == 5) {
        cells = width >> 4;
        if (width & 0xF) {
            cells++;
        }
        gBoxes[box].left = places.kind[type].left - ((u32)cells >> 1) - (cells & 1);
        gBoxes[box].right = places.kind[type].right + ((u32)cells >> 1) + 1;
        gBoxes[box].bottom = places.kind[type].top + lineCells(lines);
    }
    if (type == 6) {
        cells = width >> 4;
        if (width & 0xF) {
            cells++;
        }
        gBoxes[box].left = places.kind[6].left - cells - 1;
        gBoxes[box].right = places.kind[6].right;
        gBoxes[box].bottom = places.kind[6].top + lineCells(lines);
    }
    if (type < 2) {
        gBoxes[box].width = 0x230;
        gBoxes[box].speed = 3;
    } else if (type == 2) {
        gBoxes[box].width = (gBoxes[box].right - gBoxes[box].left - 2) * 16;
        gBoxes[box].speed = lines;
    } else {
        gBoxes[box].width = width;
        gBoxes[box].speed = lines;
    }
    *left = gBoxes[box].left;
    *top = gBoxes[box].top;
    *right = gBoxes[box].right;
    *bottom = gBoxes[box].bottom;
    *kind = type;
}
