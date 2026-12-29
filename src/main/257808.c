#include "common.h"

typedef struct {
    s32 flags;
    u8 pad[0x2C];
} E;
extern E njCnkMultiLights[];

void njCnkSetEasyMultiLightSwitch(s32 n, s32 on) {
    s32 i;

    if (n == 0) {
        for (i = 1; i < 7; i++) {
            if (on == 1) {
                njCnkMultiLights[i].flags |= 1;
            } else {
                njCnkMultiLights[i].flags &= ~1;
            }
        }
    } else if (on == 1) {
        njCnkMultiLights[n].flags |= 1;
    } else {
        njCnkMultiLights[n].flags &= ~1;
    }
}
