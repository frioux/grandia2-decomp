/* PARKED: see the score; register allocation and store order. */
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

extern BoxPlaces D_0023FBE8;

/* Cells a line of `lines` half-height lines takes. */
static inline s32 lineCells(u16 lines) {
    return ((lines * 0x18) >> 4) + (lines & 1) + 1;
}

static inline s32 widthCells(u16 width) {
    s32 cells = width >> 4;

    if (width & 0xF) {
        cells++;
    }
    return cells;
}

/* Sets up the frame of a box of `type` and returns its cells. */
void MsgBoxSetup(u8 type, u8 *left, u8 *top, u8 *right, u8 *bottom, u16 lines, u16 width, u8 *kind) {
    BoxPlaces places = D_0023FBE8;
    u8 box = places.kind[type].box;
    MsgBox *b = &gBoxes[box];

    b->kind = type;
    b->top = places.kind[type].top;
    b->left = places.kind[type].left;
    b->right = places.kind[type].right;
    b->flags = BOX_OPENING;
    b->bottom = places.kind[type].bottom;
    if (type == 2) {
        b->right = places.kind[type].left + widthCells(width) + 3;
        b->bottom = places.kind[type].top + lineCells(lines);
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
        u32 cells = widthCells(width);

        gBoxes[box].left = places.kind[type].left - (cells >> 1) - (cells & 1);
        gBoxes[box].bottom = places.kind[type].top + lineCells(lines);
        gBoxes[box].right = places.kind[type].right + (cells >> 1) + 1;
    }
    if (type == 6) {
        gBoxes[box].left = places.kind[6].left - widthCells(width) - 1;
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
