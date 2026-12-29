#include "common.h"

typedef struct {
    u16 kind;
    s16 x;
    s16 y;
} Sound;

extern void GphWipeStop(Sound *);
extern void GphWipeStart(s16, s16, s16);

void func_001F1420(u8 *object) {
    Sound *sound = (Sound *) (object + 0x20);

    if (sound->kind >= 2) {
        GphWipeStop(sound);
    } else {
        GphWipeStart(sound->x, sound->y, sound->kind);
    }
}
