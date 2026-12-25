#include "common.h"
#include "battle.h"

typedef struct {
    s8 state;
    u8 unk1;
    s8 bank;
    u8 unk3;
    s32 unk4;
} SoundStatus;

extern s32 D_00183224;
extern s32 D_00183228;
extern s32 D_0018322C;
extern s32 func_0017C828(s32, s32);
extern void func_0017C898(s32, s32, s32);

s32 func_0017C790(void) {
    SoundStatus status;

    if (D_00183224 == 0) {
        return 1;
    }
    mSdGetStatus(D_00183228, &status);
    if (status.state == 1) {
        return 0;
    }
    if (status.state == 2) {
        func_0017C828(D_00183228, D_00183224);
        func_0017C898(D_00183228, D_0018322C, 0);
        return 1;
    }
}
