#include "common.h"

typedef struct GphWipe {
    s8 active;
    s8 type;
    u8 dir;
    s8 mode;
    s8 state;
    s8 frame;
} GphWipe;
extern GphWipe gphWipe;
void func_00229AF8(s8 arg0, s8 arg1, s8 arg2) {
    gphWipe.active = 1;
    gphWipe.type = arg0;
    gphWipe.dir = arg1;
    gphWipe.mode = arg2;
    gphWipe.frame = 0;
    gphWipe.state = 0;
}
