#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern s32 btlVoiceStream;

static inline void Play(s32 handle, s32 sound) {
    SdPlayRequest request = { handle, sound, 0, 0, 0 };
    s32 (*play)(void *);

    play = mSdPlay;
    play(&request);
}

void VoicePlayStored(void) {
    if (btlVoiceStream != 0) {
        Play(SOUND_HANDLE_STREAM_B, btlVoiceStream);
        btlVoiceStream = 0;
    }
}
