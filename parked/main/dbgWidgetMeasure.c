/* score 5: the disc compares the width with 0, not with 1. Comparing with a zero (v > 0 through an inline) does that, but
   then columns gets a3 instead of a2: its priority is just above that of the flag bit, which prefers a2.

   2026-12-29: the disc's sltu operand pinned down: it is the `item->flags & 0x10` andi
   pseudo (v0), which is dead-but-reused on the else path (it is 0 there).  So the disc
   compiles something like `*w = ((item->flags & 0x10) < *w) ? *w : columns;` — but every
   spelling of that (<, >, >=, flag as a variable, assignment inside the arm) expands the
   cond_expr the jump way: `lw a1,0(s2); daddu v1,columns; sltu v0,v0,a1; movn v1,a1,v0`
   (score 435) — the *w load misses the destination and a columns copy appears, and
   columns moves to a3 with a2 left unused.  The disc instead preloads *w into the
   destination (`lw v1`) and movz-selects a2, the shape this file's `columns < *w` cond
   (the Max inline) already produces.  levers (1777 on this base, 2070 from the 435
   spelling) and permute (3 min) improve neither.  What is still missing is a source whose
   compare operand is the andi pseudo while the select keeps the load-into-destination
   shape with columns in a2. */
#include "common.h"

typedef struct  {
    s32 unk0[4];
    s32 x;
    s32 y;
} Window;
typedef struct Widget {
    s32 type;
    Window *window;
    s32 x;
    s32 y;
    u32 w;
    u32 h;
    char *text;
    struct Image *image;
    s32 flags;
    s32 line;
    s32 enabled;
    void (*action)(struct Widget *);
    void *target;
    s32 unk34[2];
    s32 top;
} Widget;
typedef struct Image {
    s32 unk0;
    s32 width;
    s32 height;
} Image;
extern s32 strlen(const char *);

static __inline__ u32 Max(u32 a, u32 b) {
    return (a > b) ? a : b;
}

void dbgWidgetMeasure(u32 *w, u32 *h, Widget *item) {
    u32 rows = 0;
    u32 columns = 0;
    if (item->text != 0) {
        rows = 1;
        if (item->type == 3) {
            columns = 0x18;
        } else {
            columns = strlen(item->text);
        }
    } else
        if (item->image != 0) {
        columns = item->image->width + 8;
        rows = item->image->height + 8;
    }
    if (item->type == 2) {
        columns++;
        if (item->text == 0) {
            rows = 1;
            columns = 1;
        }
    } else
        if (item->type == 5) {
        if (item->flags & 0x10) {
            rows = 1;
            *h = (*h != 0) ? *h : rows;
            columns = *h * 6;
            *w = (columns < *w) ? *w : columns;
        } else {
            columns = 1;
            *w = Max(*w, columns);
            rows = *w * 6;
            *h = (rows < *h) ? *h : rows;
        }
    }
    *w = (columns < (*w)) ? (*w) : (columns);
    *h = (rows < (*h)) ? (*h) : (rows);
}
