#include "common.h"

typedef struct {
    u16 kind;
    s16 x;
    s16 y;
} Sound;

extern void func_00229B20(Sound *);
extern void func_00229AF8(s16, s16, s16);

void OccWipeForward(u8 *object) {
    Sound *sound = (Sound *) (object + 0x20);

    if (sound->kind >= 2) {
        func_00229B20(sound);
    } else {
        func_00229AF8(sound->x, sound->y, sound->kind);
    }
}
