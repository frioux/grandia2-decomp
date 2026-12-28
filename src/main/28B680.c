/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern s32 picture_structure;
extern s32 top_field_first;

typedef struct {
    s32 x0, y0, x1, y1;
} Rect;
typedef struct {
    s32 x, y;
} Pt;
void _calcDMV(Rect *r, Pt *p, s32 w, s32 h) {
    if (picture_structure == 3) {
        if (top_field_first != 0) {
            r->x0 = ((w) > 0 ? ((w) + 1) >> 1 : (w) >> 1) + p->x;
            r->y0 = ((h) > 0 ? ((h) + 1) >> 1 : (h) >> 1) + p->y - 1;
            r->x1 = (((w) * 3 + ((w) > 0 ? 1 : 0)) >> 1) + p->x;
            r->y1 = (((h) * 3 + ((h) > 0 ? 1 : 0)) >> 1) + p->y + 1;
        } else {
            r->x0 = (((w) * 3 + ((w) > 0 ? 1 : 0)) >> 1) + p->x;
            r->y0 = (((h) * 3 + ((h) > 0 ? 1 : 0)) >> 1) + p->y - 1;
            r->x1 = ((w) > 0 ? ((w) + 1) >> 1 : (w) >> 1) + p->x;
            r->y1 = ((h) > 0 ? ((h) + 1) >> 1 : (h) >> 1) + p->y + 1;
        }
        return;
    }
    r->x0 = ((w) > 0 ? ((w) + 1) >> 1 : (w) >> 1) + p->x;
    r->y0 = ((h) > 0 ? ((h) + 1) >> 1 : (h) >> 1) + p->y;
    if (picture_structure == 1) {
        r->y0 = r->y0 - 1;
    } else {
        r->y0 = r->y0 + 1;
    }
}
