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
void func_00229B20(void) {
    gphWipe.active = 0;
    gphWipe.type = 0;
    gphWipe.dir = 0;
    gphWipe.mode = 0;
    gphWipe.frame = 0;
    gphWipe.state = 0;
}
