#include "common.h"

extern u8 gphWipe[];
extern s8 D_00239ECC;
extern void NoteLogAdd(s32, s32);
extern void func_00229C38(void *);
extern void func_00229D58(void *);
extern void func_00229EB0(void *);
extern void func_0022A068(void *);
extern void func_0022A810(void *);

u8 *func_00229B48(void) {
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

void func_00229B58(void) {
    s32 state;

    if (gphWipe.active == 0) {
        return;
    }
    state = gphWipe.state;
    if ((u32)state >= 7) {
        NoteLogAdd(0x90000, 0);
        gphWipe.active = 0;
        return;
    }
    switch (state) {
    case 1:
        func_00229D58(&gphWipe);
        break;
    case 2:
        func_00229EB0(&gphWipe);
        break;
    case 4:
        func_0022A068(&gphWipe);
        break;
    case 0:
    case 5:
        func_00229C38(&gphWipe);
        break;
    case 6:
        func_0022A810(&gphWipe);
        break;
    }
    if (D_00239ECC != 0 && gphWipe.mode != 2) {
        gphWipe.step++;
    }
}
