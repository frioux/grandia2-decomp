/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */
typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern volatile s32 D_003F9F50;
extern volatile s32 D_003F9F54;
extern volatile s32 D_003F9F58;
extern volatile s32 _sceCdCbCmd;
extern s32 D_01147500[];
extern sceSifClientData D_01147920;
s32 func_00295EB8(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);

s32 func_00296508(void) {
    s32 *buf;

    if (func_00295EB8(0x1E) == 0) {
        return 0;
    }
    buf = D_01147500;
    _sceCdCbCmd = 8;
    if (sceSifCallRpc(&D_01147920, 0x16, 0, NULL, 0, buf, 4, NULL, NULL) < 0) {
        SignalSema(D_003F9F54);
        _sceCdCbCmd = 0;
        return 0;
    }
    _sceCdCbCmd = 0;
    SignalSema(D_003F9F54);
    return *(s32 *)UNCACHED(buf);
}
