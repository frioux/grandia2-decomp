/* score 190: the order of the two branches for a slider's height and width. */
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

void func_00292A78(u32 *w, u32 *h, Widget *item) {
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
        rows = 1;
        if (item->flags & 0x10) {
            *h = ((*h) != 0) ? (*h) : (rows);
            columns = (*h) * 6;
            *w = (columns < (*w)) ? (*w) : (columns);
        } else {
            columns = 1;
            *w = ((*w) != 0) ? (*w) : (columns);
            do {
            }
            while (0);
            rows = (*w) * 6;
            *h = (rows < (*h)) ? (*h) : (rows);
        }
    }
    *w = (columns < (*w)) ? (*w) : (columns);
    *h = (rows < (*h)) ? (*h) : (rows);
}
