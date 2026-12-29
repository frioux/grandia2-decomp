#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    f32 originX;
    f32 originY;
    u8 pad24[4];
    u16 scaled;
    u8 pad2A[2];
    f32 scaleX;
    f32 scaleY;
    f32 centreX;
    f32 centreY;
    u16 squashed;
    u8 pad3E[2];
    f32 pivotX;
    f32 pivotY;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
} View;

void thScrollTransformPoint(View *view, f32 *px, f32 *py) {
    f32 x = (*px) - view->originX;
    f32 y = (*py) - view->originY;
    if (view->squashed == 1) {
        f32 k = ((view->a + view->b) + view->c) + view->d;
        x -= view->pivotX;
        x = (x * k) + view->pivotX;
        y -= view->pivotY;
        y = (y * k) + view->pivotY;
    }
    if (view->scaled == 1) {
        x -= view->centreX;
        y -= view->centreY;
        x *= view->scaleX;
        y *= view->scaleY;
        x += view->centreX;
        y += view->centreY;
    }
    *px = x;
    *py = y;
}
