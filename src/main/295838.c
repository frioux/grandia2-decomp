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
    void *buf;
    sceCdRMode mode;
    void *intr;
    void *pos;
} ReadBuf;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdCbCmd;
extern volatile s32 _sceCdCbCmd;
extern s32 _sceCdNCmdRecvBuf[];
extern sceSifClientData _sceCdNCmdClient;
extern ReadBuf _sceCdTocArgs;
extern u8 _sceCdTocBuf[];
s32 _sceCdCheckNCmd(s32);
void *memcpy(void *, const void *, u32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);

s32 sceCdGetToc(void *toc) {
    s32 *recv;
    s32 ret;

    if (_sceCdCheckNCmd(8) == 0) {
        return 0;
    }
    _sceCdTocArgs.lsn = (u32)_sceCdTocBuf;
    sceSifWriteBackDCache(_sceCdTocBuf, 0x810);
    sceSifWriteBackDCache(&_sceCdTocArgs, 0xC);
    _sceCdCbCmd = 3;
    recv = _sceCdNCmdRecvBuf;
    if (sceSifCallRpc(&_sceCdNCmdClient, 4, 0, &_sceCdTocArgs, 0xC, recv, 8, NULL, NULL) < 0) {
        _sceCdCbCmd = 0;
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    _sceCdCbCmd = 0;
    ret = recv[0];
    if (recv[1] == 0) {
        memcpy(toc, (void *)UNCACHED(_sceCdTocBuf), 0x400);
    } else {
        memcpy(toc, (void *)UNCACHED(_sceCdTocBuf), 0x810);
    }
    SignalSema(_sceCdNCmdSema);
    return ret;
}
