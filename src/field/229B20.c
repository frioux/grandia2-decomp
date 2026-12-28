#include "common.h"

typedef struct GphWipe {
    s8 active;
    s8 type;
    u8 dir;
    s8 mode;
    s8 state;
    s8 frame;
} GphWipe;
extern GphWipe D_002497D8;
void func_00229B20(void) {
    D_002497D8.active = 0;
    D_002497D8.type = 0;
    D_002497D8.dir = 0;
    D_002497D8.mode = 0;
    D_002497D8.frame = 0;
    D_002497D8.state = 0;
}
