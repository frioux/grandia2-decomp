/* Parked: scePadPortOpen (libpad). */
#include "common.h"
#include "sce_sif.h"
#include "sce_pad.h"

extern ScePadPort _scePadPortTable[2][4];
extern sceSifClientData _scePadClient[2];
extern const ScePadRpcBuf _scePadRpcBuf;
extern s32 _scePadDebugPrint;
extern u8 D_1140880[];

s32 sceSifCallRpc(sceSifClientData *cd, u32 fno, u32 mode, void *send, s32 ssize, void *recv, s32 rsize,
                  sceSifEndFunc end, void *para);
s32 printf(const char *, ...);
void memset(void *, s32, s32);

s32 scePadPortOpen(s32 port, s32 slot, ScePadData *area) {
    ScePadData *p;
    s32 i;
    s32 *actBuf;
    ScePadPort *entry;
    s32 temp_new;

    if ((u32) area & 0x3F) {
        if (_scePadDebugPrint != 0) {
            printf(STR_003FEB50, area);
        }
        return 0;
    }
    if (_scePadPortTable[port][slot].open == 1) {
        if (_scePadDebugPrint != 0) {
            printf(STR_003FEB80, port, slot);
        }
        return 0;
    }
    p = area;
    for (i = 1; i >= 0; i--) {
        p->frame = 0;
        p->state = 5;
        p->reqState = 2;
        p->buttonDataReady = 0;
        memset(p, 0xFF, 32);
        p->length = 0;
        p++;
    }
    _scePadRpcBuf.port.command = 1;
    _scePadRpcBuf.port.port = port;
    _scePadRpcBuf.port.slot = slot;
    _scePadRpcBuf.port.mode = (s32) area;
    if (sceSifCallRpc(_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    temp_new = D_1140880 + (slot << 6);
    actBuf = (s32 *) (temp_new + (port << 8));
    _scePadPortTable[port][slot].open = 1;
    *actBuf = 0;
    _scePadPortTable[port][slot].dmaId = 0;
    _scePadPortTable[port][slot].iopAddr = (u8 *) _scePadRpcBuf.port.iopAddr;
    _scePadPortTable[port][slot].padArea = area;
    _scePadPortTable[port][slot].actBuf = (ScePadActBuf *) actBuf;
    do {
    } while (0);
    return _scePadRpcBuf.port.result;
}
