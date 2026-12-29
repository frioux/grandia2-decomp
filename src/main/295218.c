/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceCdCbCmd;
extern s32 _sceCdReadPos;

s32 sceCdGetReadPos(void) {
    s32 *new_var;
    if (_sceCdCbCmd == 1) {
        new_var = (u8 *) (((s32) (new_var = &_sceCdReadPos)) | 0x20000000);
        return *new_var;
    }
    return 0;
}

/* volatile in delay slots */

typedef struct {
    u32 lsn;
    u32 sectors;
    u32 buf;
} sceCdRChain;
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
extern s32 _sceCdDebug;
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdNCmdBusy;
extern volatile s32 _sceCdCbCmd;
extern sceSifClientData _sceCdNCmdClient;
extern u32 _sceCdReadChainData[];
extern s32 _sceCdReadPos;

s32 _sceCdCheckNCmd(s32);
s32 sceCdNCmdDiskReady();
void _sceCdGenericCallback(s32 *);
void printf(const char *, ...);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);
extern char D_00400308[];
extern char D_00400320[];
extern char D_00400338[];
extern char D_00400368[];
extern char D_00400380[];

s32 sceCdReadChain(sceCdRChain *tag, sceCdRMode *mode) {
    s32 i;
    s32 n;
    s32 size;

    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCdCheckNCmd(3) == 0) {
        return 0;
    }
    if (_sceCdDebug > 0) {
        printf(D_00400308);
    }
    for (i = 0; i < 0xC0; i++, tag = (sceCdRChain *) ((u32 *) tag + 1)) {
        if (tag->lsn == 0xFFFFFFFF) {
            break;
        }
        _sceCdReadChainData[i] = tag->lsn;
    }
    n = i / 3 * 3;
    _sceCdReadChainData[n] = 0xFFFFFFFF;
    _sceCdReadChainData[n + 1] = 0xFFFFFFFF;
    _sceCdReadChainData[n + 2] = 0xFFFFFFFF;
    ((u8 *) _sceCdReadChainData)[0x30C] = mode->trycount;
    ((u8 *) _sceCdReadChainData)[0x30D] = mode->spindlctrl;
    ((u8 *) _sceCdReadChainData)[0x30E] = mode->datapattern;
    _sceCdReadChainData[0xC4] = (u32) &_sceCdReadPos;
    switch (mode->datapattern) {
    case 0:
        size = 0x800;
        break;
    case 1:
        size = 0x918;
        break;
    case 2:
        size = 0x924;
        break;
    default:
        size = 0x800;
        break;
    }
    _sceCdReadPos = 0;
    if (_sceCdDebug > 0) {
        printf(D_00400320);
    }
    for (i = 1; i < n; i += 3) {
        if (!(_sceCdReadChainData[i + 1] & 1)) {
            if (_sceCdDebug > 0) {
                printf(D_00400338, _sceCdReadChainData[i + 1], _sceCdReadChainData[i] * size);
            }
            sceSifWriteBackDCache((void *) _sceCdReadChainData[i + 1], _sceCdReadChainData[i] * size);
        }
    }
    sceSifWriteBackDCache(_sceCdReadChainData, 0x18);
    sceSifWriteBackDCache(&_sceCdReadPos, 4);
    if (_sceCdDebug > 0) {
        printf(D_00400368);
    }
    _sceCdCbCmd = 1;
    _sceCdNCmdBusy = 1;
    if (sceSifCallRpc(&_sceCdNCmdClient, 0xF, 1, _sceCdReadChainData, 0x314, 0, 0, _sceCdGenericCallback, &_sceCdCbCmd) < 0) {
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
