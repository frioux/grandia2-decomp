#include "common.h"

typedef struct {
    s32 flags;
    u8 pad[0x2C];
} E;
extern E D_002E73A8[];

void njCnkSetEasyMultiLightSwitch(s32 n, s32 on) {
    s32 i;

    if (n == 0) {
        for (i = 1; i < 7; i++) {
            if (on == 1) {
                D_002E73A8[i].flags |= 1;
            } else {
                D_002E73A8[i].flags &= ~1;
            }
        }
    } else if (on == 1) {
        D_002E73A8[n].flags |= 1;
    } else {
        D_002E73A8[n].flags &= ~1;
    }
}
