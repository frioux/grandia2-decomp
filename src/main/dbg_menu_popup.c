/* Creating debug menus and popping them up. */
#include "common.h"
#include "dbg.h"

s32 dbgMenuCreate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    return dbgMenuAlloc(a, b, c, d, e, f, 1, g);
}

s32 dbgSubMenuCreate(s32 a, s32 b, s32 c, s32 d) {
    return dbgMenuAlloc(0, a, b, c, 0, 0, 2, d);
}

void dbgMenuAttachPopup(s32 a, DbgMenu *s, s32 flags) {
    dbgMenuAttach(a, 0, 0, s->width, 1, s, s->type | flags);
}

void dbgMenusTrack(s32 a, s32 b, s32 owner) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (dbgMenus[i].box != 0 && dbgMenus[i].box == owner && (*dbgMenus[i].items & 0x20)) {
            dbgMenuTrack(&dbgMenus[i]);
            break;
        }
    }
}

/* Open the menu belonging to a window when its button is pressed. */
void dbgMenusPopup(s32 x, s32 y, DbgWindow *parent) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (dbgMenus[i].box != 0 && dbgMenus[i].window == parent && !(*dbgMenus[i].items & 0x20)) {
            s32 kind = dbgMenus[i].type & 0xC;

            if ((kind == 4 && (dbgPointer.pressed & 1)) || (kind == 8 && (dbgPointer.pressed & 4)) || (kind == 0xC && (dbgPointer.pressed & 2))) {
                DbgWindow *p = dbgMenus[i].window;

                dbgMenus[i].dx = x - p->x - (dbgMenus[i].width >> 1);
                dbgMenus[i].dy = y - p->y;
                dbgMenus[i].buttons = dbgPointer.pressed;
                dbgMenuOpen(&dbgMenus[i]);
                return;
            }
        }
    }
}

s32 dbgMenuIsOpen(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (dbgMenus[i].box != 0 && (*dbgMenus[i].items & 0x20)) {
            return 1;
        }
    }
    return 0;
}
