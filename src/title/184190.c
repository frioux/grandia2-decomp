#include "common.h"
#include "battle.h"
#include "slots.h"

typedef struct {
    s8 used;
    u8 unk1;
    s16 sound;
    u8 state;
    u8 unk5;
    s16 unk6;
} SoundSlot;
typedef struct {
    s8 state;
    s8 kind;
    s8 bank;
    u8 unk3;
    s32 unk4;
} SoundStatus;
typedef struct {
    s32 voiceCount;
    u8 *voices;
    s32 slotCount;
    SoundSlot *slots;
} SoundWork;
extern SoundWork titleSndManager;

extern s32 func_00184100(s32, s32);
extern s32 func_001836D0(void);
extern s32 D_0018F0FC;
extern s32 D_0018F100;
extern s32 D_0018F104;
extern void func_00184410(s32 handle, s32 arg, s32 c);
extern void func_001843A0(s32 handle, s32 x);

s32 func_00184190(s32 sound) {
    s32 i;
    SoundSlot *slot;
    SoundStatus status;

    for (i = 0; i < titleSndManager.slotCount; i++) {
        slot = &titleSndManager.slots[i];
        if (slot->used != 0 && slot->sound == sound) {
            do {
                if (slot->unk1 & 1) {
                    if (mSdGetStatus(i, &status) != -3) {
                        return i;
                    }
                    func_00184100(i, sound);
                    return i;
                }
                mSdGetStatus(i, &status);
                if (status.kind == 4) {
                    return i;
                }
            } while (0);
        }
    }
    func_00184100(func_001836D0(), sound);
}

s32 func_001842A8(void) {
    if (D_0018F0FC != 0) {
        D_0018F100 = func_00184190(D_0018F0FC);
        func_00184410(D_0018F100, D_0018F104, 0);
    } else {
        return 0;
    }
}

typedef struct {
    s8 state;
    u8 unk1[2];
    u8 busy;
    u8 unk4[0xC];
} StreamStatus;

s32 func_001842F8(void) {
    StreamStatus status;

    if (D_0018F0FC == 0) {
        return 1;
    }
    (*(s32 (**)(s32, StreamStatus *))sdGetStatusSlot)(D_0018F100, &status);
    if (status.busy != 0) {
        sdStop(D_0018F100);
        func_001842A8();
        return 0;
    }
    if (status.state == 1) {
        return 0;
    } else if (status.state == 2) {
        func_001843A0(D_0018F100, D_0018F0FC);
        return 1;
    }
}
