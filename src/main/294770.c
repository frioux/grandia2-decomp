/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */
extern void _sceCdCallbackThread(void);
extern s32 D_003F9F40;
extern s32 D_003F9F4C;
extern s32 D_003F9F58;
extern volatile s32 D_003F9F5C;
extern void (*D_003F9F8C)(s32);
extern volatile s32 D_003F9F94;
extern s32 _sceCdCbCmd;
s32 func_00294BD8(void);
void printf(const char *, ...);
void ExitDeleteThread(void);
void WaitSema(s32);
extern char D_00400210[];

void _sceCdCallbackThread(void) {
    while (1) {
        WaitSema(D_003F9F58);
        if (_sceCdCbCmd == -1) {
            D_003F9F5C = 0;
            D_003F9F4C = 0;
            _sceCdCbCmd = 0;
            ExitDeleteThread();
        }
        if (D_003F9F40 > 0) {
            printf(D_00400210, D_003F9F8C, D_003F9F94);
        }
        if (D_003F9F8C != NULL && D_003F9F94 != 0) {
            D_003F9F8C(D_003F9F94);
        }
        if (D_003F9F94 == 0xB) {
            func_00294BD8();
        }
        D_003F9F5C = 0;
    }
}
