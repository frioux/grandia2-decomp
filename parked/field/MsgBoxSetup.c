/* PARKED: about 29%. Logic transcribed from the assembly; codegen not worked on. */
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
#define LINE_CELLS(lines) ((((lines) * 0x18) >> 4) + ((lines) & 1) + 1)
#define WIDTH_CELLS(width) (((width) & 0xF) ? ((width) >> 4) + 1 : ((width) >> 4))

/* Sets up the frame of a box of `type` and returns its cells. */
void MsgBoxSetup(u8 type, u8 *left, u8 *top, u8 *right, u8 *bottom, u16 lines, u16 width, u8 *kind) {
    BoxPlaces places = D_0023FBE8;
    u8 box = places.kind[type].box;

    gBoxes[box].flags = BOX_OPENING;
    gBoxes[box].right = places.kind[type].right;
    gBoxes[box].bottom = places.kind[type].bottom;
    gBoxes[box].kind = type;
    gBoxes[box].left = places.kind[type].left;
    gBoxes[box].top = places.kind[type].top;
    if (type == 2) {
        gBoxes[box].right = places.kind[type].left + WIDTH_CELLS(width) + 3;
        gBoxes[box].bottom = places.kind[type].top + LINE_CELLS(lines);
    }
    if (type == 3) {
        gBoxes[box].left = gBoxes[box].right - (width >> 4);
        if (width & 0xF) {
            gBoxes[box].left--;
        }
        gBoxes[box].left--;
        gBoxes[box].bottom = gBoxes[box].top + LINE_CELLS(lines);
    }
    if (type == 4 || type == 5) {
        u32 cells = WIDTH_CELLS(width);

        gBoxes[places.kind[type].box].bottom = places.kind[type].top + LINE_CELLS(lines);
        gBoxes[places.kind[type].box].left = places.kind[type].left - (cells >> 1) - (cells & 1);
        gBoxes[places.kind[type].box].right = places.kind[type].right + (cells >> 1) + 1;
    }
    if (type == 6) {
        gBoxes[box].bottom = places.kind[6].top + LINE_CELLS(lines);
        gBoxes[box].left = places.kind[6].left - WIDTH_CELLS(width) - 1;
        gBoxes[box].right = places.kind[6].right;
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
