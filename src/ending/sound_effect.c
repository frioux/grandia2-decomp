#include "common.h"

extern s32 SoundPlayOnce(s16);
extern s32 SoundPlay(s32, s16);

/* plays a sound effect on a free voice */
s32 SoundPlayEffect(s16 sound) {
    volatile unsigned int unused; /* matching quirk, as is the cast below: the frame */
    s16 id;
    s32 voice;

    id = sound;
    voice = SoundPlayOnce(sound);
    return (long long)SoundPlay(voice, id); /* matching quirk */
}
