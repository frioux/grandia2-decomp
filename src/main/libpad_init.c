/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libpad, start and end: the IOP's pad server, and actuator data sent to it. */
#include "common.h"
#include "sce_sif.h"
#include "sce_pad.h"

extern ScePadPort _scePadPortTable[2][4];
extern sceSifClientData _scePadClient[2];
extern ScePadRpcBuf _scePadRpcBuf;
extern s32 _scePadDebugPrint;
extern s32 _scePadInitDone;
extern char _scePadDmaErrorStr[];
extern char _scePadVersionErrorStr[];
extern char _scePadVersionStr[];

u32 SifSetDma(sceSifDmaData *sdd, s32 len);
s32 SifDmaStat(u32 id);
s32 sceSifBindRpc(sceSifClientData *cd, u32 id, s32 mode);
s32 sceSifCallRpc(sceSifClientData *cd, u32 fno, u32 mode, void *send, s32 ssize, void *recv, s32 rsize,
                sceSifEndFunc end, void *para);
void InvalidDCache(void *start, void *end);
s32 printf(const char *, ...);
s32 _scePadPortInit(s32 mode);
s32 scePadGetPortMax(void);

void _scePadSendActDirect(s32 port, s32 slot) {
    sceSifDmaData dma[16];
    s32 *buf;
    s32 id;
    u8 *dst;

    buf = &_scePadPortTable[port][slot].actBuf->count;
    if (SifDmaStat(_scePadPortTable[port][slot].dmaId) >= 0) {
        if (_scePadDebugPrint != 0) {
            printf(_scePadDmaErrorStr);
        }
        return;
    }
    (*buf)++;
    dst = _scePadPortTable[port][slot].iopAddr + ((*buf & 1) << 5);
    InvalidDCache(buf, (u8 *)buf + 0x20);
    dma[0].data = (u32)buf;
    dma[0].addr = (u32)dst;
    dma[0].size = 0x20;
    dma[0].mode = 0;
    id = SifSetDma(dma, 1);
    if (id == 0) {
        if (_scePadDebugPrint != 0) {
            printf(_scePadDmaErrorStr);
        }
    }
    _scePadPortTable[port][slot].dmaId = id;
}

s32 scePadInit(s32 mode) {
    s32 i;
    s32 ver;

    _scePadInitDone = 1;
    while (1) {
        sceSifBindRpc(&_scePadClient[0], 0x80000100, 0);
        if (_scePadClient[0].serve != 0)
            break;
        i = 0x10000;
        do {
            i--;
        } while (i != -1);
    }
    while (1) {
        sceSifBindRpc(&_scePadClient[1], 0x80000101, 0);
        if (_scePadClient[1].serve != 0)
            break;
        i = 0x10000;
        do {
            i--;
        } while (i != -1);
    }
    ver = scePadGetPortMax();
    if ((ver >> 8) != 4) {
        if (_scePadDebugPrint != 0) {
            printf(_scePadVersionErrorStr);
            printf(_scePadVersionStr, 4, 0, ver >> 8, ver & 0xFF);
        }
        return 0;
    }
    return _scePadPortInit(mode);
}

s32 _scePadPortInit(s32 arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        _scePadPortTable[0][i].open = 0;
        _scePadPortTable[0][i].unk18 = 0;
        _scePadPortTable[0][i].unk14 = 0;
        _scePadPortTable[1][i].open = 0;
        _scePadPortTable[1][i].unk18 = 0;
        _scePadPortTable[1][i].unk14 = 0;
    }
    _scePadRpcBuf.port.command = 0x10;
    _scePadRpcBuf.port.mode = 0;
    if (sceSifCallRpc(_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    return _scePadRpcBuf.port.result;
}

s32 scePadEnd(void) {
    _scePadRpcBuf.port.command = 0xF;
    if (sceSifCallRpc(_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (_scePadRpcBuf.port.result == 1) {
        _scePadInitDone = 0;
    }
    return _scePadRpcBuf.port.result;
}
