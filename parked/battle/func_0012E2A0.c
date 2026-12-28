/* Parked: score 250. */
#include "common.h"

typedef struct {
    s32 id;
} Unk12E2A0;

typedef struct {
    s32 step;
    s32 phase;
} Unk16F098;

extern Unk16F098 D_0016F098[];

void func_0012E2A0(Unk12E2A0 *p) {
    Unk16F098 *s = &D_0016F098[p->id];
    s32 step = s->step;

    if (step < 0) {
        return;
    }
    if (step == 0 || step == 0x2C || step == 0x58) {
        s->phase = 0;
    } else if (step == 8 || step == 0x34 || step == 0x60) {
        s->phase = 1;
    } else if (step == 0x10 || step == 0x3C || step == 0x68) {
        s->phase = 2;
    } else if (step == 0x18 || step == 0x44) {
        s->phase = 3;
    }
    step++;
    s->step = step;
    if (step >= 0x71) {
        s->step = -1;
    }
}
