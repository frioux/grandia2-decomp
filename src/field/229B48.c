#include "common.h"

extern u8 gphWipe[];
extern s8 D_00239ECC;
extern void func_00207828(s32, s32);
extern void WipeDrawSlide(void *);
extern void WipeDrawDiagonal(void *);
extern void WipeDrawBars(void *);
extern void WipeDrawSides(void *);
extern void WipeDrawSlideFast(void *);

u8 *WipeGet(void) {
    return gphWipe;
}

typedef struct {
    s8 active;
    s8 state;
    s8 pad[2];
    s8 mode;
    u8 step;
} Sequence;

extern Sequence gphWipe;

void WipeUpdate(void) {
    s32 state;

    if (gphWipe.active == 0) {
        return;
    }
    state = gphWipe.state;
    if ((u32)state >= 7) {
        func_00207828(0x90000, 0);
        gphWipe.active = 0;
        return;
    }
    switch (state) {
    case 1:
        WipeDrawDiagonal(&gphWipe);
        break;
    case 2:
        WipeDrawBars(&gphWipe);
        break;
    case 4:
        WipeDrawSides(&gphWipe);
        break;
    case 0:
    case 5:
        WipeDrawSlide(&gphWipe);
        break;
    case 6:
        WipeDrawSlideFast(&gphWipe);
        break;
    }
    if (D_00239ECC != 0 && gphWipe.mode != 2) {
        gphWipe.step++;
    }
}
