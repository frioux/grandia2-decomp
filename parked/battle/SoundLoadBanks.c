/* Parked: score 540. The stores that fill the transfer are scheduled differently. */
#include "common.h"

typedef struct  {
    s32 bank;
    u8 pad4[0xDC];
} Voice0010FA80;
typedef struct  {
    s32 unk0;
    void *data;
    s32 address;
    s32 unkC;
} Transfer0010FA80;
extern s32 btlStartMode;
extern s32 D_001657F0;
extern s32 btlRageDisabled;
extern void *D_001657D0[];
extern void *btlCharacterBanks[];
extern s32 btlWorkBuffer;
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
extern s32 BtlFileLoad(void *, s32);

void SoundLoadBanks(void) {
    Transfer0010FA80 transfer;
    struct  {
        s32 voice;
        s32 volume;
        s32 pitch;
    } channel;
    s32 i;
    s32 j;
    void *data;
    D_001657F0 = 0;
    if (btlStartMode == 0) {
        ((void (*)(char *)) (*((s32 *) 0x100300)))(D_00166518);
        for (i = 0; i < 4; i++) {
            if (btlParty[i].bank != 0) {
                if ((btlRageDisabled != 0) && (btlParty[i].bank == 3)) {
                    if (BtlFileLoad(D_001657D0[7], btlWorkBuffer) == 0) {
                        return;
                    }
                    data = btlCharacterBanks[7];
                } else {
                    if (BtlFileLoad(D_001657D0[btlParty[i].bank - 1], btlWorkBuffer) == 0) {
                        return;
                    }
                    data = btlCharacterBanks[btlParty[i].bank - 1];
                }
                transfer.data = data;
                do {
                    transfer.unk0 = 0;
                }
                while (0);
                transfer.address = btlWorkBuffer;
                transfer.unkC = 0;
                ((void (*)(Transfer0010FA80 *)) (*((s32 *) 0x102248)))(&transfer);
                ((void (*)(void)) (*((s32 *) 0x102250)))();
            }
        }
        ((void (*)(char *)) (*((s32 *) 0x100300)))(D_00166520);
        if (BtlFileLoad(D_00161AE0, btlWorkBuffer) == 0) {
            return;
        }
        transfer.unk0 = 0;
        transfer.data = (void *) D_00161AD8;
        transfer.address = btlWorkBuffer;
        transfer.unkC = 0;
        ((s32 (*)(Transfer0010FA80 *)) (*((s32 *) 0x102248)))(&transfer);
        ((void (*)(void)) (*((s32 *) 0x102250)))();
        ((void (*)(char *)) (*((s32 *) 0x100300)))(D_00166530);
    }
    D_0016CB38 = 0;
    btlHeldSeHandle = 0x40;
    btlFrameSeCount = 0;
    D_0016CB40 = 0;
    btlVoiceStream = 0;
    ((s32 (*)(f32)) (*((s32 *) 0x102204)))(10.0f);
    channel.volume = 0xFF;
    channel.pitch = 0;
    for (j = 0; j < 0x80; j++) {
        channel.voice = j;
        ((void (*)(void *)) (*((s32 *) 0x10221C)))(&channel);
    }
}
