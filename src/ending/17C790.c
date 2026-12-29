#include "common.h"
#include "battle.h"

typedef struct {
    s8 state;
    u8 unk1;
    s8 bank;
    u8 unk3;
    s32 unk4;
} SoundStatus;

extern s32 gSavedStream;
extern s32 gSavedStreamSlot;
extern s32 D_0018322C;
extern s32 func_0017C828(s32, s32);
extern void func_0017C898(s32, s32, s32);

s32 SoundResumeSaved(void) {
    SoundStatus status;

    if (gSavedStream == 0) {
        return 1;
    }
    mSdGetStatus(gSavedStreamSlot, &status);
    if (status.state == 1) {
        return 0;
    }
    if (status.state == 2) {
        func_0017C828(gSavedStreamSlot, gSavedStream);
        func_0017C898(gSavedStreamSlot, D_0018322C, 0);
        return 1;
    }
}
