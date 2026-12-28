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
void func_00229AF8(s8 arg0, s8 arg1, s8 arg2) {
    D_002497D8.active = 1;
    D_002497D8.type = arg0;
    D_002497D8.dir = arg1;
    D_002497D8.mode = arg2;
    D_002497D8.frame = 0;
    D_002497D8.state = 0;
}
