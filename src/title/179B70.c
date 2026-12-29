#include "common.h"

extern s32 SoundPlayOnce(s16);
extern s32 SoundPlay(s32, s16);

s32 SoundPlayEffect(s16 arg0) {
    volatile unsigned char new_var;
    ;
    return SoundPlay(SoundPlayOnce(arg0), arg0);
}
