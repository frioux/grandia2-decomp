#include "common.h"

typedef struct {
    f32 x;
    f32 y;
} Point00117578;

#define DRAW(p) ((*(void (**)(Point00117578 *))0x100604)(p))

void func_00117578(Point00117578 *p, s32 flags) {
    DRAW(p);
    if (flags & 1) {
        p->x += 1.0f;
        DRAW(p);
        p->y += 1.0f;
        DRAW(p);
        p->x -= 1.0f;
        DRAW(p);
        p->y -= 1.0f;
    }
}
