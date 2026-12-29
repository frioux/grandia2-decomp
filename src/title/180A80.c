#include "common.h"
#include "field_draw.h"

extern void func_00180640();

/* moves a window a step nearer to its place and draws it */
void func_00180A80(MovingWindow *m, s32 kind) {
    MenuWindow w;

    if (m->frames != 0) {
        m->frames--;
        m->window.x += m->dx;
        m->window.y += m->dy;
    }
    w.unk0 = m->window.unk0;
    w.width = m->window.width;
    w.height = m->window.height;
    w.x = m->window.x;
    w.y = m->window.y;
    w.alpha = m->window.alpha;
    w.pri = m->window.pri;
    func_00180640(&w, kind);
}
