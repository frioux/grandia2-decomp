/* libcdvd: the S commands (initialise, status, clock, tray, break). */
/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"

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
    u8 c[8];
} Str8;

typedef struct {
    u8 c[16];
} Str16;

typedef struct {
    u16 id;
    u16 size;
    u8 data[0x80];
} Request;

extern s32 _sceCdDebug;
extern s32 _sceCdSCmdNum;
extern volatile s32 _sceCdSCmdSema;
extern s32 _sceCdSCmdBind;
extern sceSifClientData _sceCdSCmdClient;
extern s32 _sceCdThreadId;
extern struct ThreadParam _sceCdThreadStatus;
void _sceCdSemaInit(void);
s32 sceCdSyncS(s32);
s32 printf(const char *, ...);
void sceSifInitRpc(s32);
s32 ReferThreadStatus(s32, void *);
s32 SignalSema(s32);
s32 PollSema(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
extern char _sceCdSCmdSemaFailFmt[];
extern char _sceCdSCmdBindErrStr[];
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdCbSema;
extern volatile s32 _sceCdInitRunning;
extern s32 _sceCdInitBusy;
extern s32 _sceCdSearchFileBind;
extern s32 _sceCdNCmdBind;
extern s32 D_003F9F70;
extern s32 _sceCdDiskReadyBind;
extern s32 _sceCdSifCmdBind;
extern s32 _sceCdInitBind;
extern s32 _sceCdInitCount;
extern s32 _sceCdSCmdRecvBuf[];
extern sceSifClientData _sceCdInitClient;
extern s32 _sceCdInitSendBuf;
void _sceCdSemaExit(void);
s32 _sceCdPOffInit(void);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
s32 GetThreadId(void);
extern char _sceCdInitBindErrFmt[];
extern char _sceCdExitStr[];
extern sceSifClientData _sceCdDiskReadyClient;
extern s32 _sceCdDiskReadySendBuf;
extern char _sceCdDiskReadyStartStr[];
extern char _sceCdDiskReadyBindErrStr[];
extern char _sceCdDiskReadyEndStr[];
extern volatile s32 _sceCdCbCmd;
extern s32 _sceCdMmodeArg;
extern s32 _sceCdThreadPriorityArg;
extern s32 _sceCdNCmdNum;
extern sceSifClientData _sceCdNCmdClient;
extern Request _sceCdApplyNCmdArgs;
extern s32 _sceCdNCmdRecvBuf[];
s32 sceCdSync(s32);
void *memcpy(void *, const void *, u32);
s32 WaitSema(s32);
extern s32 _sceCdTrayReqArg;

s32 _sceCdCheckSCmd(s32 arg0) {
    s32 i;

    _sceCdSemaInit();
    if (_sceCdSCmdSema != PollSema(_sceCdSCmdSema)) {
        if (_sceCdDebug > 0) {
            printf(_sceCdSCmdSemaFailFmt, arg0, _sceCdSCmdNum);
        }
        return 0;
    }
    _sceCdSCmdNum = arg0;
    ReferThreadStatus(_sceCdThreadId, &_sceCdThreadStatus);
    if (sceCdSyncS(1) != 0) {
        SignalSema(_sceCdSCmdSema);
        return 0;
    }
    sceSifInitRpc(0);
    i = _sceCdSCmdBind;
    if (i < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCdSCmdClient, 0x80000593, 0) < 0) {
                if (_sceCdDebug > 0) {
                    printf(_sceCdSCmdBindErrStr);
                }
                for (i = 0x100000; i != -1; i--) {
                }
                continue;
            }
            if (_sceCdSCmdClient.serve != 0) {
                break;
            }
            for (i = 0x100000; i != -1; i--) {
            }
        }
        _sceCdSCmdBind = 0;
    }
    return 1;
}

s32 sceCdInit(s32 arg0) {
    s32 ret;
    s32 i;
    s32 r1;
    s32 r2;
    s32 r3;
    s32 result;

    if (sceCdSyncS(1) != 0) {
        return 0;
    }
    sceSifInitRpc(0);
    _sceCdThreadId = GetThreadId();
    _sceCdInitRunning = 1;
    _sceCdSearchFileBind = -1;
    _sceCdNCmdBind = -1;
    D_003F9F70 = -1;
    _sceCdSCmdBind = -1;
    _sceCdDiskReadyBind = -1;
    _sceCdSifCmdBind = -1;
    _sceCdInitBind = -1;
    _sceCdInitBusy = -1;
    _sceCdInitCount++;
    while (1) {
        ret = sceSifBindRpc(&_sceCdInitClient, 0x80000592, 0);
        if (ret < 0) {
            if (_sceCdDebug > 0) {
                printf(_sceCdInitBindErrFmt, ret, _sceCdInitCount);
            }
            i = 0x100000;
            do {
                i--;
            } while (i != -1);
        } else if (_sceCdInitClient.serve != 0) {
            _sceCdInitSendBuf = arg0;
            _sceCdInitBind = 0;
            sceSifWriteBackDCache(&_sceCdInitSendBuf, 4);
            ret = sceSifCallRpc(&_sceCdInitClient, 0, 0, &_sceCdInitSendBuf, 4, _sceCdSCmdRecvBuf, 0x10, 0, 0);
            break;
        } else {
            i = 0x100000;
            do {
                i--;
            } while (i != -1);
        }
    }
    if (ret < 0) {
        _sceCdInitRunning = 0;
        return 0;
    }
    r1 = *(s32 *)UNCACHED(&_sceCdSCmdRecvBuf[1]);
    r2 = *(s32 *)UNCACHED(&_sceCdSCmdRecvBuf[2]);
    r3 = *(s32 *)UNCACHED(&_sceCdSCmdRecvBuf[3]);
    result = 1;
    if (r3 != 0xFF) {
        if (r3 == 0xFE) {
            _sceCdDebug = 1;
        } else if (r1 / 256 < 2 || r2 / 256 < 2) {
            result = 2;
        }
    }
    _sceCdInitRunning = 0;
    switch (arg0) {
    case 0:
    case 1:
        break;
    case 5:
        if (_sceCdDebug > 0) {
            printf(_sceCdExitStr);
        }
        _sceCdSemaExit();
        _sceCdNCmdSema = -1;
        _sceCdSCmdSema = -1;
        _sceCdCbSema = -1;
        goto out;
    }
    _sceCdSemaInit();
    _sceCdPOffInit();
out:
    return result;
}

s32 sceCdDiskReady(s32 arg0) {
    s32 i;
    s32 *buf;

    if (_sceCdDebug > 0) {
        printf(_sceCdDiskReadyStartStr);
    }
    _sceCdSemaInit();
    if (_sceCdSCmdSema != PollSema(_sceCdSCmdSema)) {
        return 6;
    }
    if (sceCdSyncS(1) != 0) {
        SignalSema(_sceCdSCmdSema);
        return (arg0 != 8) ? 6 : -1;
    }
    do {
        sceSifInitRpc(0);
        i = _sceCdDiskReadyBind;
    } while (0);
    if (i < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCdDiskReadyClient, 0x8000059A, 0) < 0) {
                if (_sceCdDebug > 0) {
                    printf(_sceCdDiskReadyBindErrStr);
                }
                for (i = 0x100000; i != -1; i--) {
                }
                continue;
            }
            if (_sceCdDiskReadyClient.serve != 0) {
                break;
            }
            for (i = 0x100000; i != -1; i--) {
            }
        }
        _sceCdDiskReadyBind = 0;
    }
    _sceCdDiskReadySendBuf = arg0;
    sceSifWriteBackDCache(&_sceCdDiskReadySendBuf, 4);
    buf = _sceCdSCmdRecvBuf;
    if (sceSifCallRpc(&_sceCdDiskReadyClient, 0, 0, &_sceCdDiskReadySendBuf, 4, buf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return (arg0 != 8) ? 6 : -1;
    }
    if (_sceCdDebug > 0) {
        printf(_sceCdDiskReadyEndStr);
    }
    SignalSema(_sceCdSCmdSema);
    return *(s32 *)UNCACHED(buf);
}

s32 sceCdBreak(void) {
    s32 *buf;

    if (_sceCdCheckSCmd(0x1E) == 0) {
        return 0;
    }
    buf = _sceCdSCmdRecvBuf;
    _sceCdCbCmd = 8;
    if (sceSifCallRpc(&_sceCdSCmdClient, 0x16, 0, NULL, 0, buf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        _sceCdCbCmd = 0;
        return 0;
    }
    _sceCdCbCmd = 0;
    SignalSema(_sceCdSCmdSema);
    return *(s32 *)UNCACHED(buf);
}

s32 sceCdGetDiskType(void) {
    if (_sceCdCheckSCmd(1) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&_sceCdSCmdClient, 3, 0, NULL, 0, _sceCdSCmdRecvBuf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return 0;
    }
    SignalSema(_sceCdSCmdSema);
    return *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
}

s32 sceCdStatus(void) {
    s32 r;

    if (_sceCdCheckSCmd(2) == 0) {
        return -1;
    }
    if (sceSifCallRpc(&_sceCdSCmdClient, 0xC, 0, NULL, 0, _sceCdSCmdRecvBuf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return -1;
    }
    r = *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
    SignalSema(_sceCdSCmdSema);
    if (_sceCdDebug >= 2) {
        printf(STR_00400480);
    }
    return r;
}

s32 sceCdGetError(void) {
    if (_sceCdCheckSCmd(3) == 0) {
        return -1;
    }
    if (sceSifCallRpc(&_sceCdSCmdClient, 4, 0, NULL, 0, _sceCdSCmdRecvBuf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return -1;
    }
    SignalSema(_sceCdSCmdSema);
    return *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
}

s32 sceCdRI(Str8 *out, s32 *status) {
    s32 r;

    if (_sceCdCheckSCmd(4) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&_sceCdSCmdClient, 6, 0, NULL, 0, _sceCdSCmdRecvBuf, 0x10, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return 0;
    }
    *out = *(Str8 *)UNCACHED(&_sceCdSCmdRecvBuf[2]);
    *status = *(s32 *)UNCACHED(&_sceCdSCmdRecvBuf[1]);
    r = *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
    SignalSema(_sceCdSCmdSema);
    return r;
}

s32 sceCdRM(Str16 *out, s32 *status) {
    s32 r;

    if (_sceCdCheckSCmd(5) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&_sceCdSCmdClient, 0x1A, 0, NULL, 0, _sceCdSCmdRecvBuf, 0x18, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return 0;
    }
    *out = *(Str16 *)UNCACHED(&_sceCdSCmdRecvBuf[2]);
    *status = *(s32 *)UNCACHED(&_sceCdSCmdRecvBuf[1]);
    r = *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
    SignalSema(_sceCdSCmdSema);
    return r;
}

s32 sceCdMmode(s32 arg0) {
    s32 r;
    s32 *p;

    if (_sceCdCheckSCmd(0x22) == 0) {
        return 0;
    }
    p = &_sceCdMmodeArg;
    *p = arg0;
    sceSifWriteBackDCache(p, 4);
    if (sceSifCallRpc(&_sceCdSCmdClient, 0x22, 0, p, 4, _sceCdSCmdRecvBuf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return 0;
    }
    r = *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
    SignalSema(_sceCdSCmdSema);
    return r;
}

s32 sceCdChangeThreadPriority(s32 arg0) {
    s32 r;
    s32 *p;

    if (_sceCdCheckSCmd(0x23) == 0) {
        return -1;
    }
    p = &_sceCdThreadPriorityArg;
    *p = arg0;
    sceSifWriteBackDCache(p, 4);
    if (sceSifCallRpc(&_sceCdSCmdClient, 0x23, 0, p, 4, _sceCdSCmdRecvBuf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return -1;
    }
    r = *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
    SignalSema(_sceCdSCmdSema);
    return r;
}

s32 sceCdReadClock(Str8 *out) {
    s32 r;

    if (_sceCdCheckSCmd(0xF) == 0) {
        return 0;
    }
    if (_sceCdDebug > 0) {
        printf(STR_00400490);
    }
    if (sceSifCallRpc(&_sceCdSCmdClient, 1, 0, NULL, 0, _sceCdSCmdRecvBuf, 0x10, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return 0;
    }
    *out = *(Str8 *)UNCACHED(&_sceCdSCmdRecvBuf[1]);
    if (_sceCdDebug > 0) {
        printf(STR_004004B0);
    }
    r = *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
    SignalSema(_sceCdSCmdSema);
    return r;
}

/* Send a parameter block to the CD/DVD server. */
s32 sceCdApplyNCmd(u8 id, const void *data, u32 size) {
    s32 i;

    WaitSema(_sceCdNCmdSema);
    _sceCdNCmdNum = 0xE;
    sceCdSync(0);
    if (_sceCdDebug > 0) {
        printf(STR_004004D0);
    }
    sceSifInitRpc(0);
    if (_sceCdNCmdBind < 0) {
        for (;;) {
            if (sceSifBindRpc(&_sceCdNCmdClient, 0x80000595, 0) < 0) {
                if (_sceCdDebug > 0) {
                    printf(STR_004004E0);
                }
                for (i = 0x100000; i != -1; i--) {
                }
                continue;
            }
            if (_sceCdNCmdClient.serve != 0) {
                _sceCdNCmdBind = 0;
                break;
            }
            for (i = 0x100000; i != -1; i--) {
            }
        }
    }
    _sceCdApplyNCmdArgs.id = id;
    _sceCdApplyNCmdArgs.size = size;
    memcpy(_sceCdApplyNCmdArgs.data, data, size);
    if (_sceCdDebug > 0) {
        printf(STR_004004F8);
    }
    sceSifWriteBackDCache(&_sceCdApplyNCmdArgs, 0x84);
    while (sceSifCallRpc(&_sceCdNCmdClient, 0xC, 0, &_sceCdApplyNCmdArgs, 0x84, _sceCdNCmdRecvBuf, 4, NULL, NULL) < 0) {
    }
    if (_sceCdDebug > 0) {
        printf(STR_00400508);
    }
    SignalSema(_sceCdNCmdSema);
    return 1;
}

s32 sceCdTrayReq(s32 arg0, s32 *status) {
    s32 r;
    s32 *p;

    if (_sceCdCheckSCmd(0x1A) == 0) {
        return -1;
    }
    p = &_sceCdTrayReqArg;
    *p = arg0;
    sceSifWriteBackDCache(p, 4);
    if (sceSifCallRpc(&_sceCdSCmdClient, 5, 0, p, 4, _sceCdSCmdRecvBuf, 8, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return -1;
    }
    if (status != NULL) {
        *status = *(s32 *)UNCACHED(&_sceCdSCmdRecvBuf[1]);
    }
    r = *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
    SignalSema(_sceCdSCmdSema);
    return r;
}
