/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_cd.h"

/* volatile in delay slots */
typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    u32 lsn;
    u32 sectors;
    u32 buf;
    sceCdRMode mode;
    s32 intr;
    s32 pos;
} ReadBuf;

extern s32 _sceCdDebug;
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern volatile s32 _sceCdNCmdBusy;
extern volatile s32 _sceCdCbCmd;
extern sceSifClientData _sceCdNCmdClient;
extern u32 D_01146840[];
extern ReadBuf D_01146900;
extern s32 D_01146C80;
s32 _sceCdCheckNCmd(s32);
s32 sceCdNCmdDiskReady(void);
void _sceCdAlignReadBuffer(s32);
void _sceCdGenericCallback(s32 *);
void printf(const char *, ...);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);
extern char D_00400380[];
extern char D_00400390[];

s32 sceCdRead(u32 lsn, u32 sectors, void *buf, sceCdRMode *mode) {
    s32 size;

    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCdCheckNCmd(4) == 0) {
        return 0;
    }
    D_01146900.lsn = lsn;
    D_01146900.sectors = sectors;
    D_01146900.buf = (u32) buf;
    D_01146900.mode.trycount = mode->trycount;
    D_01146900.mode.spindlctrl = mode->spindlctrl;
    D_01146900.mode.datapattern = mode->datapattern;
    D_01146900.intr = (s32) D_01146840;
    D_01146900.pos = (s32) &D_01146C80;
    switch (mode->datapattern) {
    case 0:
        size = sectors * 0x800;
        break;
    case 1:
        size = sectors * 0x918;
        break;
    case 2:
        size = sectors * 0x924;
        break;
    default:
        size = sectors * 0x800;
        break;
    }
    D_01146C80 = 0;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(D_01146840, 0x90);
    sceSifWriteBackDCache(&D_01146900, 0x18);
    sceSifWriteBackDCache(&D_01146C80, 4);
    if (_sceCdDebug > 0) {
        printf(D_00400390);
    }
    _sceCdCbCmd = 1;
    _sceCdNCmdBusy = 1;
    if (sceSifCallRpc(&_sceCdNCmdClient, 1, 1, &D_01146900, 0x18, NULL, 0, _sceCdAlignReadBuffer, D_01146840) < 0) {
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

s32 func_002956F8(u32 lsn, u32 sectors, void *buf, sceCdRMode *mode) {
    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCdCheckNCmd(5) == 0) {
        return 0;
    }
    D_01146900.lsn = lsn;
    D_01146900.sectors = sectors;
    D_01146900.buf = (u32) buf;
    D_01146900.mode.trycount = mode->trycount;
    D_01146900.mode.spindlctrl = mode->spindlctrl;
    D_01146900.mode.datapattern = mode->datapattern;
    D_01146900.intr = (s32) D_01146840;
    D_01146900.pos = (s32) &D_01146C80;
    sceSifWriteBackDCache(&D_01146900, 0x18);
    _sceCdCbCmd = 1;
    _sceCdNCmdBusy = 1;
    if (sceSifCallRpc(&_sceCdNCmdClient, 0xD, 1, &D_01146900, 0x18, NULL, 0, _sceCdGenericCallback, &_sceCdCbCmd) < 0) {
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
