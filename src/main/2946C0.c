/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 D_003F9F4C;
extern volatile s32 D_003F9F50;
extern volatile s32 D_003F9F54;
extern volatile s32 D_003F9F58;
extern volatile s32 D_003F9F5C;
extern volatile s32 D_003F9F60;
extern void (*D_003F9F8C)(s32);
extern volatile s32 D_003F9F94;
extern s32 _sceCdCbCmd;
void _sceCdGenericCallback(s32 *);
s32 iSignalSema(s32);

void _sceCdGenericCallback(s32 *arg0) {
    (*(volatile s32 *)&_sceCdCbCmd) = *arg0;
    D_003F9F94 = (*(volatile s32 *)&_sceCdCbCmd);
    if (D_003F9F60 != 0 && (*(volatile s32 *)&_sceCdCbCmd) == 0xB) {
        (*(volatile s32 *)&_sceCdCbCmd) = 0;
        D_003F9F5C = 0;
        return;
    }
    iSignalSema(D_003F9F50);
    if (D_003F9F4C != 0 && D_003F9F8C != 0) {
        iSignalSema(D_003F9F58);
    } else {
        D_003F9F5C = 0;
    }
    (*(volatile s32 *)&_sceCdCbCmd) = 0;
}
