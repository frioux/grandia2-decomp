#include "common.h"

extern u8 D_2497D8[];
extern s8 D_00239ECC;
extern void func_00207828(s32, s32);
extern void func_00229C38(void *);
extern void func_00229D58(void *);
extern void func_00229EB0(void *);
extern void func_0022A068(void *);
extern void func_0022A810(void *);

u8 *func_00229B48(void) {
    return D_2497D8;
}

typedef struct {
    s8 active;
    s8 state;
    s8 pad[2];
    s8 mode;
    u8 step;
} Sequence;

extern Sequence D_002497D8;

void func_00229B58(void) {
    s32 state;

    if (D_002497D8.active == 0) {
        return;
    }
    state = D_002497D8.state;
    if ((u32)state >= 7) {
        func_00207828(0x90000, 0);
        D_002497D8.active = 0;
        return;
    }
    switch (state) {
    case 1:
        func_00229D58(&D_002497D8);
        break;
    case 2:
        func_00229EB0(&D_002497D8);
        break;
    case 4:
        func_0022A068(&D_002497D8);
        break;
    case 0:
    case 5:
        func_00229C38(&D_002497D8);
        break;
    case 6:
        func_0022A810(&D_002497D8);
        break;
    }
    if (D_00239ECC != 0 && D_002497D8.mode != 2) {
        D_002497D8.step++;
    }
}
