#include "common.h"

extern s32 SoundPlayOnce(s16);
extern s32 SoundPlay(s32, s16);

s32 SoundPlayEffect(s16 arg0) {
    volatile unsigned int new_var2;
    s16 new_var3;
    s32 new_var;
    new_var3 = arg0;
    new_var = SoundPlayOnce(arg0);
    ;
    return (long long) SoundPlay(new_var, new_var3);
  do { } while (0);
}
