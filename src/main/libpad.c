/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libpad: the controller ports' state, modes, actuators and buttons. */
#include "common.h"
#include "sce_sif.h"
#include "sce_pad.h"

extern ScePadPort _scePadPortTable[2][4];
extern sceSifClientData _scePadClient[2];
extern ScePadRpcBuf _scePadRpcBuf;
extern char *_scePadReqStateStrTable[3];
extern char *_scePadStateStrTable[8];
extern char _scePadEmptyStr[];

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, s32, s32);
void InvalidDCache(void *start, void *end);
void memcpy(void *, void *, s32);
void strcpy(char *, char *);
void _scePadSendActDirect(s32 port, s32 slot);
ScePadData *_scePadGetDmaStr(s32 port, s32 slot);
s32 scePadSetReqState(s32 port, s32 slot, s32 state);

s32 scePadPortClose(s32 port, s32 slot) {
    ScePadRpcBuf *r;

    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    r = &_scePadRpcBuf;
    r->port.command = 0xE;
    r->port.port = port;
    r->port.slot = slot;
    r->port.mode = 1;
    if (sceSifCallRpc(_scePadClient, 1, 0, r, 0x80, r, 0x80, 0, 0) < 0) {
        return 0;
    }
    _scePadPortTable[port][slot].open = 0;
    return r->port.result;
}

ScePadData *_scePadGetDmaStr(s32 port, s32 slot) {
    ScePadData *area;
    s16 past; /* 0x80 when the first is behind the second */

    area = _scePadPortTable[port][slot].padArea;
    InvalidDCache(area, (u8 *)area + 2 * sizeof(ScePadData));
    past = (area[0].frame < area[1].frame) << 7;
    return (ScePadData *)((u8 *)area + past);
}

s32 scePadGetFrameCount(s32 port, s32 slot) {
    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    return _scePadGetDmaStr(port, slot)->frame;
}

s32 scePadRead(s32 port, s32 slot, s32 arg2) {
    ScePadData *r;

    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    r = _scePadGetDmaStr(port, slot);
    memcpy(arg2, r, r->length);
    return r->length;
}

u8 scePadGetState(s32 port, s32 slot) {
    ScePadData *p;

    if (_scePadPortTable[port][slot].open == 0) {
        return 0x63;
    }
    p = _scePadGetDmaStr(port, slot);
    if (p->state == 6) {
        if (p->reqState == 2) {
            return 5;
        }
    }
    return p->state;
}

void scePadReqIntToStr(u32 state, char *str) {
    if (state < 8) {
        strcpy(str, _scePadReqStateStrTable[state]);
        return;
    }
    *str = _scePadEmptyStr[0];
}

s32 scePadSetReqState(s32 port, s32 slot, s32 arg2) {
    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    _scePadGetDmaStr(port, slot)->reqState = arg2;
    return 1;
}

u8 scePadGetReqState(s32 port, s32 slot) {
    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    return _scePadGetDmaStr(port, slot)->reqState;
}

void scePadStateIntToStr(u32 state, char *str) {
    if (state < 4) {
        strcpy(str, _scePadStateStrTable[state]);
        return;
    }
    *str = _scePadEmptyStr[0];
}

s32 scePadInfoAct(s32 port, s32 slot, s32 idx, s32 term) {
    ScePadData *p;

    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    p = _scePadGetDmaStr(port, slot);
    if (p->currentTask != 1) {
        return 0;
    }
    if (p->modeConfig < 2) {
        return 0;
    }
    if (idx >= p->nrOfActuators) {
        return 0;
    }
    if (idx == -1) {
        return p->nrOfActuators;
    }
    switch (term) {
    case 1:
        return p->actData[idx][0];
    case 2:
        return p->actData[idx][1];
    case 3:
        return p->actData[idx][2];
    case 4:
        return p->actData[idx][3];
    }
    return 0;
}

s32 scePadInfoComb(s32 port, s32 slot, s32 idx, s32 term) {
    ScePadData *p;

    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    p = _scePadGetDmaStr(port, slot);
    if (p->currentTask != 1) {
        return 0;
    }
    if (p->modeConfig < 2) {
        return 0;
    }
    if (idx == -1) {
        return p->numActComb;
    }
    if (idx >= p->numActComb) {
        return 0;
    }
    switch (term) {
    case -1:
        return p->actComb[idx][0];
    case 0:
        return p->actComb[idx][1];
    case 1:
        return p->actComb[idx][2];
    case 2:
        return p->actComb[idx][3];
    }
    return 0;
}

s32 scePadInfoMode(s32 port, s32 slot, s32 kind, s32 idx) {
    ScePadData *p;

    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    p = _scePadGetDmaStr(port, slot);
    if (p->currentTask != 1) {
        return 0;
    }
    if (p->reqState == 2) {
        return 0;
    }
    switch (kind) {
    case 1:
        if (p->modeCurId == 0xF3) {
            return 0;
        }
        return p->modeCurId >> 4;
    case 2:
        if (p->modeConfig == 1) {
            return 0;
        }
        return p->modeTable[p->modeCurOffs];
    case 3:
        if (p->modeConfig == 1) {
            return 0;
        }
        return p->modeCurOffs;
    case 4:
        if (p->modeConfig == 1) {
            return 0;
        }
        if (idx == -1) {
            return p->nrOfModes;
        }
        if (idx < p->nrOfModes) {
            return p->modeTable[idx];
        }
        return 0;
    }
    return 0;
}

s32 scePadSetMainMode(s32 port, s32 slot, s32 arg2, s32 arg3) {
    _scePadRpcBuf.mainMode.offs = arg2;
    _scePadRpcBuf.mainMode.lock = arg3;
    _scePadRpcBuf.mainMode.port = port;
    _scePadRpcBuf.mainMode.slot = slot;
    _scePadRpcBuf.mainMode.command = 6;
    if (sceSifCallRpc(_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (_scePadRpcBuf.mainMode.result == 1) {
        scePadSetReqState(port, slot, 2);
    }
    return _scePadRpcBuf.mainMode.result;
}

s32 scePadSetActDirect(s32 port, s32 slot, u8 *arg2) {
    ScePadActBuf *pkt;
    s32 i;

    if (_scePadGetDmaStr(port, slot)->currentTask != 1) {
        return 0;
    }
    pkt = _scePadPortTable[port][slot].actBuf;
    for (i = 0; i < 6; i++) {
        pkt->data[i] = arg2[i];
    }
    pkt->unk8 = 6;
    pkt->unk4 = 1;
    _scePadSendActDirect(port, slot);
    return 1;
}

s32 scePadSetActAlign(s32 port, s32 slot, u8 *arg2) {
    s32 i;
    ScePadRpcBuf *b;

    b = &_scePadRpcBuf;

    b->actAlign.command = 8;
    b->actAlign.port = port;
    b->actAlign.slot = slot;
    for (i = 0; i < 6; i++) {
        b->actAlign.align[i] = arg2[i];
    }
    if (sceSifCallRpc(_scePadClient, 1, 0, b, 0x80, b, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (b->actAlign.result == 1) {
        scePadSetReqState(port, slot, 2);
    }
    return b->actAlign.result;
}

s32 scePadGetButtonMask(s32 port, s32 slot) {
    ScePadData *p;

    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    p = _scePadGetDmaStr(port, slot);
    if (p->currentTask != 1) {
        return 0;
    }
    if (p->modeConfig < 2) {
        return 0;
    }
    if (p->model < 2) {
        return 0;
    }
    return (s64)p->buttonMask[0] + ((s64)p->buttonMask[1] << 8) + ((s64)p->buttonMask[2] << 16) + ((s64)p->buttonMask[3] << 24);
}

s32 scePadSetButtonInfo(s32 port, s32 slot, s32 arg2) {
    ScePadRpcBuf *b;

    b = &_scePadRpcBuf;

    b->buttonInfo.command = 10;
    b->buttonInfo.port = port;
    b->buttonInfo.slot = slot;
    b->buttonInfo.mask = arg2;
    if (sceSifCallRpc(_scePadClient, 1, 0, b, 0x80, b, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (b->buttonInfo.result == 1) {
        scePadSetReqState(port, slot, 2);
    }
    return b->buttonInfo.result;
}

s32 scePadInfoPressMode(s32 port, s32 slot) {
    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    return scePadGetButtonMask(port, slot) == 0x3FFFF;
}

s32 scePadEnterPressMode(s32 port, s32 slot) {
    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    return scePadSetButtonInfo(port, slot, 0xFFF);
}

s32 scePadExitPressMode(s32 port, s32 slot) {
    if (_scePadPortTable[port][slot].open == 0) {
        return 0;
    }
    return scePadSetButtonInfo(port, slot, 0);
}

s32 scePadSetVrefParam(s32 port, s32 slot, ScePadVrefParam *arg2) {
    ScePadRpcBuf *b;

    b = &_scePadRpcBuf;

    b->vref.command = 11;
    b->vref.port = port;
    b->vref.slot = slot;
    b->vref.param = *arg2;
    if (sceSifCallRpc(_scePadClient, 1, 0, b, 0x80, b, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (b->vref.result == 1) {
        scePadSetReqState(port, slot, 2);
    }
    return b->vref.result;
}

s32 scePadGetModVersion(void) {
    _scePadRpcBuf.port.command = 0xc;
    if (sceSifCallRpc(_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    return _scePadRpcBuf.port.result;
}

s32 scePadGetSlotMax(s32 port) {
    _scePadRpcBuf.port.port = port;
    _scePadRpcBuf.port.command = 13;
    if (sceSifCallRpc(_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    return _scePadRpcBuf.port.result;
}

s32 scePadGetPortMax(void) {
    _scePadRpcBuf.port.command = 0x12;
    if (sceSifCallRpc(_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    return _scePadRpcBuf.port.result;
}

s32 _scePadRpcCmd14(s32 port) {
    _scePadRpcBuf.cmd14.arg = port;
    _scePadRpcBuf.cmd14.command = 0x14;
    if (sceSifCallRpc(_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    return _scePadRpcBuf.cmd14.result;
}
