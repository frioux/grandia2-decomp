#include "common.h"
#pragma oldas

typedef struct {
    u8 pad0[0x30];
    s16 *key;
    u8 pad34[4];
    f32 time;
} Anim0010C908;

extern s32 D_00165650;

void func_0010C908(Anim0010C908 *anim, f32 time) {
    s16 *key = anim->key;

    anim->time = time;
    if (key != 0) {
        do {
            if (*key < 0) {
                key = 0;
                anim->key = 0;
            } else if (*key < anim->time) {
                key += 2;
                key += *key + 1;
                anim->key = key;
            } else {
                key = 0;
            }
        } while (key != 0);
    }
    D_00165650 = 0;
}
