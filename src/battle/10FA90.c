#include "common.h"
#include "slots.h"
#include "battle.h"

typedef struct {
    s32 bank;
    u8 pad4[0xDC];
} Voice0010FA80;
extern s32 btlStartMode;
extern s32 D_001657F0;
extern s32 btlRageDisabled;
extern void *D_001657D0[];
extern s32 btlCharacterBanks[];
extern void *btlWorkBuffer;
extern s32 D_00161AD8;
extern char D_00161AE0[];
extern Voice0010FA80 btlParty[];
extern char D_00166518[];
extern char D_00166520[];
extern char D_00166530[];
extern s32 btlVoiceStream;
extern s32 D_0016CB38;
extern s32 btlHeldSeHandle;
extern s32 D_0016CB40;
extern s32 btlFrameSeCount;
extern s32 BtlFileLoad(void *, void *);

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
                if ((btlRageDisabled != 0) && (btlParty[i].bank == 3)) {
                    if (BtlFileLoad(D_001657D0[7], btlWorkBuffer) == 0) {
                        return;
                    }
                    bank = btlCharacterBanks[7];
                } else {
                    if (BtlFileLoad(D_001657D0[btlParty[i].bank - 1], btlWorkBuffer) == 0) {
                        return;
                    }
                    bank = btlCharacterBanks[btlParty[i].bank - 1];
                }
                request.bank = bank;
                request.unk0 = 0;
                request.data = btlWorkBuffer;
                request.unkC = 0;
                ((s32 (*)(SdBankRequest *))*(s32 *)sdLoadBankSlot)(&request);
                ((void (*)(void))*(s32 *)sdFlushSlot)();
            }
        }
        ((void (*)(char *))*(s32 *)gdFsChangeDirSlot)(D_00166520);
        if (BtlFileLoad(D_00161AE0, btlWorkBuffer) == 0) {
            return;
        }
        request.unk0 = 0;
        request.bank = D_00161AD8;
        request.data = btlWorkBuffer;
        request.unkC = 0;
        ((s32 (*)(SdBankRequest *))*(s32 *)sdLoadBankSlot)(&request);
        ((void (*)(void))*(s32 *)sdFlushSlot)();
        ((void (*)(char *))*(s32 *)gdFsChangeDirSlot)(D_00166530);
    }
    D_0016CB38 = 0;
    btlHeldSeHandle = 0x40;
    btlFrameSeCount = 0;
    D_0016CB40 = 0;
    btlVoiceStream = 0;
    ((s32 (*)(f32))*(s32 *)func_0027A8B0_3Slot)(10.0f);
    channel.volume = 0xFF;
    channel.time = 0;
    for (j = 0; j < 0x80; j++) {
        channel.handle = j;
        ((void (*)(void *))*(s32 *)sdSetVolumeSlot)(&channel);
    }
}
