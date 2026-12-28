#include "common.h"
#include "battle.h"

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
extern void func_00184410(s32, s32, s32);

void func_00184BF8(void) {
    s32 i;
    SoundStatus status;
    SoundSlot *slot;

    for (i = 0; i < 0x40; i++) {
        slot = &titleSndManager.slots[i];
        if (slot->used != 0) {
            if (mSdGetStatus(i, &status) != -3) {
                switch (status.kind) {
                case 4:
                    if (status.bank != 0xE) {
                        func_00184410(i, 0, 0x30);
                    }
                    break;
                case 5:
                    if (slot->used != 0) {
                        func_00184410(i, 0, 0x30);
                    }
                    break;
                }
            }
        }
    }
}
