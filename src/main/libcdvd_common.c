/* libcdvd: callbacks, semaphores, position conversion and power off. */
/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_mc.h"

/* volatile in delay slots */

#define itob(i) ((i) / 10 * 16 + (i) % 10)

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
    s32 init_priority;
    s32 attr;
    s32 option;
    s32 pad[2];
} ThreadParam;

typedef struct {
    s32 n0;
    s32 n1;
    u8 *dst0;
    u8 *dst1;
    u8 buf0[0x40];
    u8 buf1[0x40];
} Xfer;

typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} sceCdlLOCCD;

typedef struct  {
    u32 header[9];
    void *serve;
} sceSifClientData;

s32 iSignalSema(s32);
s32 CreateSema(SemaParam *);
void SetAlarm(s32, void (*)(), s32);
void WaitSema(s32);
s32 DeleteSema(s32);
extern void (*sceCdCbfunc)(s32);
s32 sceCdSync(s32);
extern s32 _sceCdCbThreadId;
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern volatile s32 _sceCdNCmdBusy;
extern volatile s32 _sceCdInitRunning;
extern volatile s32 sceCdCbfunc_num;
extern volatile s32 _sceCdCbCmd;
extern s32 _sceCdDebug;
s32 _sceCdPOffInit(void);
s32 printf(const char *, ...);
void ExitDeleteThread(void);
extern s32 _sceCdThreadId;
extern ThreadParam _sceCdCbThreadParam;
s32 GetThreadId(void);
s32 StartThread(s32, void *);
s32 ChangeThreadPriority(s32, s32);
extern u8 _sceCdThreadStatus[];
s32 ReferThreadStatus(s32, void *);
s32 CreateThread(void *);
extern char threadGp[];
s32 SignalSema(s32);
extern s32 _sceCdInitBusy;
extern sceSifClientData _sceCdPOffClient;
extern s32 _sceCdPOffCbArg;
void sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);

void _sceCdSleepAlarmHandler(s32 a, s32 b, s32 c) {
    iSignalSema(c);
}

void _sceCdSleep(u16 arg0) {
    SemaParam param;
    s32 sema;

    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    SetAlarm(arg0, _sceCdSleepAlarmHandler, sema);
    WaitSema(sema);
    DeleteSema(sema);
}

s32 sceCdCallback(s32 arg0) {
    s32 old;

    if (sceCdSync(1) != 0) {
        return 0;
    }
    old = (s32)sceCdCbfunc;
    sceCdCbfunc = (void (*)(s32))arg0;
    return old;
}

void _sceCdGenericCallback(s32 *arg0) {
    (*(volatile s32 *)&_sceCdCbCmd) = *arg0;
    sceCdCbfunc_num = (*(volatile s32 *)&_sceCdCbCmd);
    if (_sceCdInitRunning != 0 && (*(volatile s32 *)&_sceCdCbCmd) == 0xB) {
        (*(volatile s32 *)&_sceCdCbCmd) = 0;
        _sceCdNCmdBusy = 0;
        return;
    }
    iSignalSema(_sceCdNCmdSema);
    if (_sceCdCbThreadId != 0 && sceCdCbfunc != 0) {
        iSignalSema(_sceCdCbSema);
    } else {
        _sceCdNCmdBusy = 0;
    }
    (*(volatile s32 *)&_sceCdCbCmd) = 0;
}

void _sceCdCallbackThread(void) {
    while (1) {
        WaitSema(_sceCdCbSema);
        if (_sceCdCbCmd == -1) {
            _sceCdNCmdBusy = 0;
            _sceCdCbThreadId = 0;
            _sceCdCbCmd = 0;
            ExitDeleteThread();
        }
        if (_sceCdDebug > 0) {
            printf(STR_00400210, sceCdCbfunc, sceCdCbfunc_num);
        }
        if (sceCdCbfunc != NULL && sceCdCbfunc_num != 0) {
            sceCdCbfunc(sceCdCbfunc_num);
        }
        if (sceCdCbfunc_num == 0xB) {
            _sceCdPOffInit();
        }
        _sceCdNCmdBusy = 0;
    }
}

s32 sceCdInitEeCB(s32 prio, void *stack, s32 size) {
    s32 ret = 1;
    s32 *p = &_sceCdCbThreadId;

    if (*p == 0) {
        _sceCdThreadId = GetThreadId();
        ReferThreadStatus(_sceCdThreadId, &_sceCdThreadStatus);
        _sceCdCbThreadParam.stackSize = size;
        _sceCdCbThreadParam.gp = &threadGp;
        _sceCdCbThreadParam.entry = _sceCdCallbackThread;
        _sceCdCbThreadParam.stack = stack;
        _sceCdCbThreadParam.priority = prio;
        *p = CreateThread(&_sceCdCbThreadParam);
        StartThread(*p, NULL);
    } else {
        ChangeThreadPriority(*p, prio);
        ret = 0;
    }
    return ret;
}

void _sceCdAlignReadBuffer(s32 arg0) {
    Xfer *p;
    s32 i;
    u8 *d;

    p = (Xfer *)(arg0 | 0x20000000);
    if (p->n0 > 0) {
        d = p->dst0;
        for (i = 0; i < p->n0; i++) {
            d[i] = p->buf0[i];
        }
    }
    if (p->n1 > 0) {
        d = p->dst1;
        for (i = 0; i < p->n1; i++) {
            d[i] = p->buf1[i];
        }
    }
    _sceCdGenericCallback(&_sceCdCbCmd);
}

void _sceCdSemaInit(void) {
    SemaParam a;

    if (_sceCdNCmdSema == -1 || _sceCdSCmdSema == -1) {
        a.option = 0;
        a.initCount = 1;
        a.maxCount = 1;
        _sceCdNCmdSema = CreateSema(&a);
        _sceCdSCmdSema = CreateSema(&a);
        a.initCount = 0;
        _sceCdCbSema = CreateSema(&a);
        _sceCdNCmdBusy = 0;
    }
}

void _sceCdSemaExit(void) {
    if (_sceCdCbThreadId != 0) {
        _sceCdCbCmd = (double) (-1);
  do { } while (0); /* needed to match: it stops a store being moved */
        SignalSema(_sceCdCbSema);
    }
    DeleteSema(_sceCdNCmdSema);
    DeleteSema(_sceCdSCmdSema);
    DeleteSema(_sceCdCbSema);
}

sceCdlLOCCD *sceCdIntToPos(int i, sceCdlLOCCD *p) {
    i += 150;
    p->sector = itob(i % 75);
    i /= 75;
    p->second = itob(i % 60);
    i /= 60;
    p->minute = itob(i);
    return p;
}

s32 sceCdPosToInt(void *arg0) {
    u8 temp_a1;
    u8 temp_a3;
    u8 temp_t0;

    temp_a3 = *(u8 *)((u8 *)(arg0) + 0);
    temp_t0 = *(u8 *)((u8 *)(arg0) + 1);
    temp_a1 = *(u8 *)((u8 *)(arg0) + 2);
    return (((((((temp_a3 >> 4) * 0xA) + (temp_a3 & 0xF)) * 0x3C) + (((temp_t0 >> 4) * 0xA) + (temp_t0 & 0xF))) * 0x4B) + (((temp_a1 >> 4) * 0xA) + (temp_a1 & 0xF))) - 0x96;
}

s32 _sceCdPOffInit(void) {
    s32 n;
    s32 i;
    sceSifInitRpc(0);
    if (_sceCdInitBusy < 0) {
        n = 0;
        while (1) {
            if (sceSifBindRpc(&_sceCdPOffClient, 0x80000596, 0) < 0) {
                if (_sceCdDebug > 0) {
                    printf(STR_00400238);
                }
                for (i = 0x100000; i != (-1); i--) {
                }
                continue;
            }
            if (_sceCdPOffClient.serve != 0) {
                break;
            }
            for (i = 0x100000; i != (-1); i--) {
            }
            if ((n++) > 0x10) {
                return 0;
            }
        }
        do {
            _sceCdInitBusy = 0;
        } while (0);
    }
    _sceCdPOffCbArg = 0xB;
    if (sceSifCallRpc(&_sceCdPOffClient, 1, 1, NULL, 0, NULL, 0, _sceCdGenericCallback, &_sceCdPOffCbArg) < 0) {
        return 0;
    }
    return 1;
}
