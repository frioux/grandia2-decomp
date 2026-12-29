#include "common.h"
#include "battle.h"

typedef struct {
    s8 state;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} SoundStatus;
typedef struct {
    s16 id;
    s16 unk2;
    s16 handle;
    s16 state;
    s16 unk8;
    s16 unkA;
    s16 flags;
    u8 unkE[0x5E];
} Voice;
typedef struct {
    s32 voiceCount;
    Voice *voices;
    s32 slotCount;
} VoiceWork;
extern VoiceWork endingSndManager;

s32 SoundSetVoiceKeep(s32 id, s32 keep) {
    s32 i;
    SoundStatus status;
    Voice *voice;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        voice = &endingSndManager.voices[i];
        if (voice->id == id) {
            if (keep != 0) {
                if (voice->flags & 1) {
                    return 1;
                }
                voice->state = 0;
                voice->flags |= 1;
                return 1;
            } else {
                voice->state = 0;
                voice->flags &= ~1;
                mSdGetStatus(voice->handle, &status);
                if (status.state > 0) {
                    mSdStop(voice->handle);
                }
                return 1;
            }
        }
    }
    return 0;
}
