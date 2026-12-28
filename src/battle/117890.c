#include "common.h"
#include "slots.h"

typedef struct {
    s32 state;
    s32 unk4;
    s32 unk8;
    u8 padC[7];
    u8 unk13;
    s32 unk14;
    s32 unk18;
} Unk16CC10;

extern Unk16CC10 D_16CC10;
extern void func_00117960(void);

#define SET_STATE ((void (**)(s32, s32))njColorBlendingModeSlot)

void func_00117890(void) {
    if (D_16CC10.state != 0) {
        if (D_16CC10.unk4 >= D_16CC10.unk8 && D_16CC10.unk13 == 0) {
            D_16CC10.state = 0;
            return;
        }
        SET_STATE[0](0, D_16CC10.unk14);
        SET_STATE[0](1, D_16CC10.unk18);
        if (D_16CC10.state == 1) {
            func_00117960();
        }
        SET_STATE[0](0, 8);
        SET_STATE[0](1, 6);
    }
}
