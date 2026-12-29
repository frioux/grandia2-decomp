/* libcdvd: the drive's N commands (read, seek, stop) and waiting for them. */
/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"
#include "sce_cd.h"

/* volatile in delay slots */

#define UNCACHED(p) ((u32)(p) | 0x20000000)

typedef struct ThreadParam {
    s32 status;
    void *entry;
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
    s32 waitType;
    s32 waitId;
    s32 wakeupCount;
} ThreadParam;

typedef struct {
    u32 lsn;
    u32 sectors;
    u32 buf;
} sceCdRChain;

typedef struct {
    u32 lsn;
    u32 sectors;
    u32 buf;
    sceCdRMode mode;
    s32 intr;
    s32 pos;
} ReadBuf;

extern s32 _sceCdDebug;
extern s32 _sceCdNCmdNum;
extern volatile s32 _sceCdNCmdSema;
extern s32 _sceCdNCmdBind;
extern sceSifClientData _sceCdNCmdClient;
extern s32 _sceCdThreadId;
extern struct ThreadParam _sceCdThreadStatus;
void _sceCdSemaInit(void);
s32 sceCdSync(s32);
s32 printf(const char *, ...);
void sceSifInitRpc(s32);
s32 ReferThreadStatus(s32, void *);
s32 SignalSema(s32);
s32 PollSema(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
extern char _sceCdNCmdSemaFailFmt[];
extern char _sceCdNCmdBindErrStr[];
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern s32 _sceCdNCmdRecvBuf[];
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
extern volatile s32 _sceCdCbCmd;
extern s32 _sceCdReadPos;
extern volatile s32 _sceCdNCmdBusy;
extern u32 _sceCdReadChainData[];
void _sceCdGenericCallback(s32 *);
void sceSifWriteBackDCache(void *, s32);
extern u32 _sceCdReadIntrData[];
extern ReadBuf _sceCdReadArgs;
void _sceCdAlignReadBuffer(s32);
extern ReadBuf _sceCdTocArgs;
extern u8 _sceCdTocBuf[];
void *memcpy(void *, const void *, u32);
extern s32 _sceCdSeekLsn;
void _sceCdSleep(u16);
s32 sceSifCheckStatRpc(void *);
extern u8 _sceCdNCmdWaitStr[];
extern sceSifClientData _sceCdSCmdClient;
extern u8 _sceCdSCmdWaitStr[];

s32 _sceCdCheckNCmd(s32 arg0) {
    s32 i;

    _sceCdSemaInit();
    if (_sceCdNCmdSema != PollSema(_sceCdNCmdSema)) {
        if (_sceCdDebug > 0) {
            printf(_sceCdNCmdSemaFailFmt, arg0, _sceCdNCmdNum);
        }
        return 0;
    }
    _sceCdNCmdNum = arg0;
    ReferThreadStatus(_sceCdThreadId, &_sceCdThreadStatus);
    if (sceCdSync(1) != 0) {
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    sceSifInitRpc(0);
    i = _sceCdNCmdBind;
    if (i < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCdNCmdClient, 0x80000595, 0) < 0) {
                if (_sceCdDebug > 0) {
                    printf(_sceCdNCmdBindErrStr);
                }
                for (i = 0x100000; i != -1; i--) {
                }
                continue;
            }
            if (_sceCdNCmdClient.serve != 0) {
                break;
            }
            for (i = 0x100000; i != -1; i--) {
            }
        }
        _sceCdNCmdBind = 0;
    }
    return 1;
}

s32 sceCdNCmdDiskReady(void) {
    if (_sceCdCheckNCmd(2) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&_sceCdNCmdClient, 0xE, 0, NULL, 0, _sceCdNCmdRecvBuf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    SignalSema(_sceCdNCmdSema);
    return *(s32 *)UNCACHED(_sceCdNCmdRecvBuf);
}

s32 sceCdGetReadPos(void) {
    s32 *new_var;
    if (_sceCdCbCmd == 1) {
        new_var = (u8 *) (((s32) (new_var = &_sceCdReadPos)) | 0x20000000);
        return *new_var;
    }
    return 0;
}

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
        printf(STR_00400308);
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
        printf(STR_00400320);
    }
    for (i = 1; i < n; i += 3) {
        if (!(_sceCdReadChainData[i + 1] & 1)) {
            if (_sceCdDebug > 0) {
                printf(STR_00400338, _sceCdReadChainData[i + 1], _sceCdReadChainData[i] * size);
            }
            sceSifWriteBackDCache((void *) _sceCdReadChainData[i + 1], _sceCdReadChainData[i] * size);
        }
    }
    sceSifWriteBackDCache(_sceCdReadChainData, 0x18);
    sceSifWriteBackDCache(&_sceCdReadPos, 4);
    if (_sceCdDebug > 0) {
        printf(STR_00400368);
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
        printf(STR_00400380);
    }
    return 1;
}

s32 sceCdRead(u32 lsn, u32 sectors, void *buf, sceCdRMode *mode) {
    s32 size;

    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCdCheckNCmd(4) == 0) {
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
    _sceCdReadPos = 0;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(_sceCdReadIntrData, 0x90);
    sceSifWriteBackDCache(&_sceCdReadArgs, 0x18);
    sceSifWriteBackDCache(&_sceCdReadPos, 4);
    if (_sceCdDebug > 0) {
        printf(STR_00400390);
    }
    _sceCdCbCmd = 1;
    _sceCdNCmdBusy = 1;
    if (sceSifCallRpc(&_sceCdNCmdClient, 1, 1, &_sceCdReadArgs, 0x18, NULL, 0, _sceCdAlignReadBuffer, _sceCdReadIntrData) < 0) {
        _sceCdCbCmd = 0;
        _sceCdNCmdBusy = 0;
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    if (_sceCdDebug > 0) {
        printf(STR_00400380);
    }
    return 1;
}

s32 sceCdReadIOPm(u32 lsn, u32 sectors, void *buf, sceCdRMode *mode) {
    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCdCheckNCmd(5) == 0) {
        return 0;
    }
    _sceCdReadArgs.lsn = lsn;
    _sceCdReadArgs.sectors = sectors;
    _sceCdReadArgs.buf = (u32) buf;
    _sceCdReadArgs.mode.trycount = mode->trycount;
    _sceCdReadArgs.mode.spindlctrl = mode->spindlctrl;
    _sceCdReadArgs.mode.datapattern = mode->datapattern;
    _sceCdReadArgs.intr = (s32) _sceCdReadIntrData;
    _sceCdReadArgs.pos = (s32) &_sceCdReadPos;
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
        printf(STR_00400380);
    }
    return 1;
}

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

s32 sceCdStandby(void) {
    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCdCheckNCmd(0xA) == 0) {
        return 0;
    }
    _sceCdCbCmd = 5;
    _sceCdNCmdBusy = 1;
    if (sceSifCallRpc(&_sceCdNCmdClient, 6, 1, NULL, 0, NULL, 0, _sceCdGenericCallback, &_sceCdCbCmd) < 0) {
        _sceCdCbCmd = 0;
        _sceCdNCmdBusy = 0;
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    return 1;
}

s32 sceCdStop(void) {
    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCdCheckNCmd(0xB) == 0) {
        return 0;
    }
    _sceCdCbCmd = 6;
    _sceCdNCmdBusy = 1;
    if (sceSifCallRpc(&_sceCdNCmdClient, 7, 1, NULL, 0, NULL, 0, _sceCdGenericCallback, &_sceCdCbCmd) < 0) {
        _sceCdCbCmd = 0;
        _sceCdNCmdBusy = 0;
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    return 1;
}

s32 sceCdPause(void) {
    if (sceCdNCmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCdCheckNCmd(0xC) == 0) {
        return 0;
    }
    _sceCdCbCmd = 7;
    _sceCdNCmdBusy = 1;
    if (sceSifCallRpc(&_sceCdNCmdClient, 8, 1, NULL, 0, NULL, 0, _sceCdGenericCallback, &_sceCdCbCmd) < 0) {
        _sceCdCbCmd = 0;
        _sceCdNCmdBusy = 0;
        SignalSema(_sceCdNCmdSema);
        return 0;
    }
    return 1;
}

s32 sceCdSync(s32 arg0) {
    if (arg0 == 0) {
        if (_sceCdDebug > 0) {
            printf(_sceCdNCmdWaitStr);
        }
        while (_sceCdNCmdBusy != 0 || sceSifCheckStatRpc(&_sceCdNCmdClient) != 0) {
            _sceCdSleep(0x3C);
        }
        return 0;
    }
    if (_sceCdNCmdBusy != 0 || sceSifCheckStatRpc(&_sceCdNCmdClient) != 0) {
        return 1;
    }
    return 0;
}

s32 sceCdSyncS(s32 arg0) {
    if (arg0 == 0) {
        if (_sceCdDebug > 0) {
            printf(_sceCdSCmdWaitStr);
        }
        while (sceSifCheckStatRpc(&_sceCdSCmdClient) != 0) {
            _sceCdSleep(0x78);
        }
        return 0;
    }
    return sceSifCheckStatRpc(&_sceCdSCmdClient);
}
