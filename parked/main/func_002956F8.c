/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 60 */
#include "common.h"

/* volatile in delay slots */
typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} sceCdRMode;
typedef struct {
    u32 lsn;
    u32 sectors;
    void *buf;
    sceCdRMode mode;
    void *intr;
    void *pos;
} ReadBuf;

extern s32 _sceCdDebug;
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern volatile s32 _sceCdNCmdBusy;
extern volatile s32 _sceCdCbCmd;
extern sceSifClientData _sceCdNCmdClient;
extern u32 _sceCdReadIntrData[];
extern ReadBuf _sceCdReadArgs;
extern s32 _sceCdReadPos;
s32 _sceCdCheckNCmd(s32);
s32 sceCdNCmdDiskReady(void);
void _sceCdGenericCallback(s32 *);
void printf(const char *, ...);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);
extern char D_00400380[];

s32 sceCdReadIOPm(u32 lsn, u32 sectors, void *buf, sceCdRMode *mode) {
    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCdCheckNCmd(5) == 0) {
        return 0;
    }
    _sceCdReadArgs.lsn = lsn;
    _sceCdReadArgs.sectors = sectors;
    _sceCdReadArgs.buf = buf;
    _sceCdReadArgs.mode.trycount = mode->trycount;
    _sceCdReadArgs.mode.spindlctrl = mode->spindlctrl;
    _sceCdReadArgs.mode.datapattern = mode->datapattern;
    _sceCdReadArgs.intr = _sceCdReadIntrData;
    _sceCdReadArgs.pos = &_sceCdReadPos;
    sceSifWriteBackDCache(&_sceCdReadArgs, 0x18);
    _sceCdCbCmd = 1;
    _sceCdNCmdBusy = 1;
    if (sceSifCallRpc(&_sceCdNCmdClient, 0xD, 1, &_sceCdReadArgs, 0x18, NULL, 0, _sceCdGenericCallback, &_sceCdCbCmd) < 0) {
        _sceCdCbCmd = 0;
        _sceCdNCmdBusy = 0;
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    if (_sceCdDebug > 0) {
        printf(D_00400380);
    }
    return 1;
}
