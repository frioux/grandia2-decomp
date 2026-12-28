/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */
typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

extern volatile s32 D_003F9F50;
extern volatile s32 D_003F9F54;
extern volatile s32 D_003F9F58;
extern volatile s32 D_003F9F5C;
extern volatile s32 _sceCdCbCmd;
extern sceSifClientData D_011467C0;
extern s32 D_011474D0;
s32 func_00295010(s32);
s32 sceCdNCmdDiskReady(void);
void _sceCdGenericCallback(s32 *);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);

s32 sceCdSeek(u32 lsn) {
    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (func_00295010(9) == 0) {
        return 0;
    }
    D_011474D0 = lsn;
    sceSifWriteBackDCache(&D_011474D0, 4);
    _sceCdCbCmd = 4;
    D_003F9F5C = 1;
    if (sceSifCallRpc(&D_011467C0, 5, 1, &D_011474D0, 4, NULL, 0, _sceCdGenericCallback, &_sceCdCbCmd) < 0) {
        _sceCdCbCmd = 0;
        D_003F9F5C = 0;
        SignalSema(D_003F9F50);
        return 0;
    }
    return 1;
}
