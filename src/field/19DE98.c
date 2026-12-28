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
    s32 key;
    s16 handle;
    u8 unk6[0x1E];
    s32 volume;
    u8 unk28[0x44];
} Voice;
typedef struct {
    s32 voiceCount;
    Voice *voices;
} VoiceWork;
extern VoiceWork gSndManager;

extern void func_0019DE20(s32, s32, s32);
extern void func_0019C4C8(s32, s32);

void func_0019DE98(s32 bank, s32 volume, s32 time) {
    s32 i;
    SoundStatus status;
    Voice *voice;
    s32 count = gSndManager.voiceCount;

    for (i = 0; i < count; i++) {
        voice = &gSndManager.voices[i];
        mSdGetStatus(voice->handle, &status);
        if (status.bank == bank) {
            voice->volume = volume;
            func_0019DE20(voice->handle, volume, time);
        }
    }
    func_0019C4C8(bank, volume);
}
