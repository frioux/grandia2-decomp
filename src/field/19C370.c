#include "common.h"
#include "snd_manager.h"

extern s8 *D_00237244;

typedef struct {
    s8 state;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} SoundStatus;
extern SoundWork D_0018C9B0;

s32 func_0019C370(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x100) {
        return 0;
    }
    return D_00237244[i * 8] == 0;
}
