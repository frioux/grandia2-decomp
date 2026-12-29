/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */
typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern volatile s32 _sceCdNCmdBusy;
extern volatile s32 _sceCdCbCmd;
extern sceSifClientData _sceCdNCmdClient;
extern s32 _sceCdSeekLsn;
s32 _sceCdCheckNCmd(s32);
s32 sceCdNCmdDiskReady(void);
void _sceCdGenericCallback(s32 *);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);

s32 sceCdSeek(u32 lsn) {
    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCdCheckNCmd(9) == 0) {
        return 0;
    }
    _sceCdSeekLsn = lsn;
    sceSifWriteBackDCache(&_sceCdSeekLsn, 4);
    _sceCdCbCmd = 4;
    _sceCdNCmdBusy = 1;
    if (sceSifCallRpc(&_sceCdNCmdClient, 5, 1, &_sceCdSeekLsn, 4, NULL, 0, _sceCdGenericCallback, &_sceCdCbCmd) < 0) {
        _sceCdCbCmd = 0;
        _sceCdNCmdBusy = 0;
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    return 1;
}
