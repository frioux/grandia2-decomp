#include "common.h"
#include "slots.h"
#include "battle.h"

typedef struct {
    s32 bank;
    u8 pad4[0xDC];
} Voice0010FA80;
extern s32 btlStartMode;
extern s32 D_001657F0;
extern s32 D_001656DC;
extern void *D_001657D0[];
extern s32 btlCharacterBanks[];
extern void *D_00161878;
extern s32 D_00161AD8;
extern char D_00161AE0[];
extern Voice0010FA80 btlParty[];
extern char D_00166518[];
extern char D_00166520[];
extern char D_00166530[];
extern s32 D_0016CB34;
extern s32 D_0016CB38;
extern s32 D_0016CB3C;
extern s32 D_0016CB40;
extern s32 D_0016CB44;
extern s32 func_00144890(void *, void *);

void SoundLoadBanks(void) {
    SdBankRequest request;
    SdVolumeRequest channel;
    s32 i;
    s32 j;
    s32 bank;
    D_001657F0 = 0;
    if (btlStartMode == 0) {
        ((void (*)(char *))*(s32 *)gdFsChangeDirSlot)(D_00166518);
        for (i = 0; i < 4; i++) {
            if (btlParty[i].bank != 0) {
                if ((D_001656DC != 0) && (btlParty[i].bank == 3)) {
                    if (func_00144890(D_001657D0[7], D_00161878) == 0) {
                        return;
                    }
                    bank = btlCharacterBanks[7];
                } else {
                    if (func_00144890(D_001657D0[btlParty[i].bank - 1], D_00161878) == 0) {
                        return;
                    }
                    bank = btlCharacterBanks[btlParty[i].bank - 1];
                }
                request.bank = bank;
                request.unk0 = 0;
                request.data = D_00161878;
                request.unkC = 0;
                ((s32 (*)(SdBankRequest *))*(s32 *)sdLoadBankSlot)(&request);
                ((void (*)(void))*(s32 *)sdFlushSlot)();
            }
        }
        ((void (*)(char *))*(s32 *)gdFsChangeDirSlot)(D_00166520);
        if (func_00144890(D_00161AE0, D_00161878) == 0) {
            return;
        }
        request.unk0 = 0;
        request.bank = D_00161AD8;
        request.data = D_00161878;
        request.unkC = 0;
        ((s32 (*)(SdBankRequest *))*(s32 *)sdLoadBankSlot)(&request);
        ((void (*)(void))*(s32 *)sdFlushSlot)();
        ((void (*)(char *))*(s32 *)gdFsChangeDirSlot)(D_00166530);
    }
    D_0016CB38 = 0;
    D_0016CB3C = 0x40;
    D_0016CB44 = 0;
    D_0016CB40 = 0;
    D_0016CB34 = 0;
    ((s32 (*)(f32))*(s32 *)func_0027A8B0_3Slot)(10.0f);
    channel.volume = 0xFF;
    channel.time = 0;
    for (j = 0; j < 0x80; j++) {
        channel.handle = j;
        ((void (*)(void *))*(s32 *)sdSetVolumeSlot)(&channel);
    }
}
