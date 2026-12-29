/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 1365 */
#include "common.h"

typedef struct sceSifCmdHdr {
    u32 psize : 8;
    u32 dsize : 24;
    u32 dest;
    s32 fcode;
    u32 opt;
} sceSifCmdHdr;
typedef struct sceSifCmdInitPkt {
    sceSifCmdHdr hdr;
    void *buf;
} sceSifCmdInitPkt;
typedef void (*sceSifCmdHandler)(void *pkt, void *data);
typedef struct sceSifCmdHandlerData {
    sceSifCmdHandler handler;
    void *harg;
} sceSifCmdHandlerData;
typedef struct sceSifCmdCtrl {
    void *pktbuf;
    void *cmdbuf;
    void *iopbuf;
    sceSifCmdHandlerData *sys_cmd_handlers;
    u32 nr_sys_handlers;
    sceSifCmdHandlerData *usr_cmd_handlers;
    u32 nr_usr_handlers;
    s32 *sregs;
} sceSifCmdCtrl;
extern s32 _sceSifCmdInitDone;
extern u8 _sceSifCmdPktBuf[0x80];
extern u8 _sceSifCmdRecvBuf[0x40];
extern sceSifCmdInitPkt _sceSifCmdInitPkt;
extern s32 _sceSifCmdDmacHandlerId;
extern sceSifCmdCtrl _sceSifCmdData;
extern sceSifCmdHandlerData _sceSifSysCmdHandlers[32];
extern s32 _sceSifSregs[32];

struct sceSifCmdHdr;
void _sceSifCmdChangeAddr(void *, void *);
void sceSifInitCmd(void);
u32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
typedef struct  {
    u8 pad0[0xC];
    s32 unkC;
    void *unk10;
} Pkt;
s32 AddDmacHandler(s32, void *, s32);
void FlushCache();
void SifSetDChain(void);
s32 SifSetReg(u32, u32);
u32 SifGetReg(u32);
s32 EnableDmac(s32);
void DIntr(void);
void EIntr(void);
void _sceSifCmdSetSreg(void);
void _sceSifCmdIntrHandler(void);

void sceSifInitCmd(void) {
    s32 i;
    u32 v;
    Pkt *p;
    DIntr();
    do {
        if (_sceSifCmdInitDone != 0) {
            EIntr();
            return;
        }
    }
    while (0);
    _sceSifCmdData.pktbuf = (void *) (((u32) _sceSifCmdPktBuf) | 0x20000000);
    _sceSifCmdInitDone = 1;
    _sceSifCmdData.cmdbuf = (void *) (((u32) _sceSifCmdRecvBuf) | 0x20000000);
    _sceSifCmdData.nr_sys_handlers = 32;
    _sceSifCmdData.iopbuf = 0;
    _sceSifCmdData.sys_cmd_handlers = _sceSifSysCmdHandlers;
    _sceSifCmdData.usr_cmd_handlers = 0;
    _sceSifCmdData.nr_usr_handlers = 0;
    _sceSifCmdData.sregs = _sceSifSregs;
    for (i = 0; i < 32; i++) {
        _sceSifSysCmdHandlers[i].handler = 0;
        _sceSifSysCmdHandlers[i].harg = 0;
    }
    for (i = 31; i >= 0; i--) {
        _sceSifSregs[i] = 0;
    }
    _sceSifSysCmdHandlers[0].handler = _sceSifCmdChangeAddr;
    _sceSifSysCmdHandlers[0].harg = &_sceSifCmdData;
    _sceSifSysCmdHandlers[1].handler = _sceSifCmdSetSreg;
    _sceSifSysCmdHandlers[1].harg = &_sceSifCmdData;
    i = 32;
    EIntr();
    FlushCache(0, 0);
    if ((*((volatile u32 *) 0x1000E010)) & 0x20) {
        *((volatile u32 *) 0x1000E010) = i;
    }
    if (!((*((volatile u32 *) 0x1000C000)) & 0x100)) {
        SifSetDChain();
    }
    _sceSifCmdDmacHandlerId = AddDmacHandler(5, _sceSifCmdIntrHandler, 0);
    EnableDmac(5);
    v = SifGetReg(0x80000000);
    _sceSifCmdData.iopbuf = (void *) v;
    if (v != 0) {
        _sceSifCmdInitPkt.buf = _sceSifCmdPktBuf;
        sceSifSendCmd(0x80000000, &_sceSifCmdInitPkt, 0x14, 0, 0, 0);
        return;
    }
    while (!(SifGetReg(4) & 0x20000)) {
    }
    v = SifGetReg(2);
    _sceSifCmdData.iopbuf = (void *) v;
    SifSetReg(0x80000000, v);
    SifSetReg(0x80000001, (u32) (&_sceSifCmdData));
    _sceSifCmdInitPkt.buf = _sceSifCmdPktBuf;
    _sceSifCmdInitPkt.hdr.opt = 0;
    sceSifSendCmd(0x80000002, &_sceSifCmdInitPkt, 0x14, 0, 0, 0);
}
