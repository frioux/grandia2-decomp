/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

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
    s32 cmd;
    sceCdRMode mode;
} StreamBuf;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 _sceCdDebug;
extern s32 _sceCdNCmdSema;
extern s32 _sceCdNCmdRecvBuf[];
extern sceSifClientData _sceCdNCmdClient;
extern StreamBuf D_01147AF0;
s32 _sceCdCheckNCmd(s32);
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);
void printf(const char *, ...);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);
extern char D_00400380[];
extern char D_004005F8[];
extern char D_00400610[];

s32 sceCdStream(u32 lsn, u32 sectors, void *buf, s32 cmd, sceCdRMode *mode) {
    s32 r;

    if (_sceCdCheckNCmd(0xF) == 0) {
        return 0;
    }
    if (_sceCdDebug > 0) {
        printf(D_004005F8);
    }
    D_01147AF0.lsn = lsn;
    D_01147AF0.sectors = sectors;
    D_01147AF0.buf = buf;
    D_01147AF0.cmd = cmd;
    if (mode != NULL) {
        D_01147AF0.mode.trycount = mode->trycount;
        D_01147AF0.mode.spindlctrl = mode->spindlctrl;
        D_01147AF0.mode.datapattern = mode->datapattern;
    }
    if (_sceCdDebug > 0) {
        printf(D_00400610);
    }
    sceSifWriteBackDCache(&D_01147AF0, 0x14);
    if (sceSifCallRpc(&_sceCdNCmdClient, 9, 0, &D_01147AF0, 0x14, _sceCdNCmdRecvBuf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    if (_sceCdDebug > 0) {
        printf(D_00400380);
    }
    r = *(s32 *)UNCACHED(_sceCdNCmdRecvBuf);
    SignalSema(_sceCdNCmdSema);
    return r;
}
