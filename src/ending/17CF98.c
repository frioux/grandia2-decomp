#include "common.h"
#include "battle.h"
#include "sound_slots.h"

extern SoundWork endingSndManager;

s32 SoundSetVoiceKeep(s32 id, s32 keep) {
    s32 i;
    SoundStatus status;
    Voice *voice;

    for (i = 0; i < endingSndManager.slotCount; i++) {
        voice = &((Voice *)endingSndManager.voices)[i];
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
