/* libcdvd: streaming. */
/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_cd.h"

extern char D_00400380[];
#include "sce_sif.h"

/* volatile in delay slots */

#define UNCACHED(p) ((u32)(p) | 0x20000000)

typedef struct {
    u32 lsn;
    u32 sectors;
    void *buf;
    s32 cmd;
    sceCdRMode mode;
} StreamBuf;

extern s32 _sceCdStreamMode;
extern sceCdRMode _sceCdStRMode;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);
extern s32 _sceCdDebug;
s32 printf(const char *, ...);
void sceSifWriteBackDCache(void *, s32);
extern volatile s32 _sceCdNCmdSema;
extern s32 _sceCdNCmdRecvBuf[];
extern sceSifClientData _sceCdNCmdClient;
extern StreamBuf _sceCdStreamArgs;
s32 _sceCdCheckNCmd(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 SignalSema(s32);

s32 sceCdStInit(u32 arg0, u32 arg1, void *arg2) {
    _sceCdStreamMode = 0;
    return sceCdStream(arg0, arg1, arg2, 5, &_sceCdStRMode);
}

s32 sceCdStStart(u32 arg0, sceCdRMode *arg1) {
    _sceCdStreamMode = 1;
    return sceCdStream(arg0, 0, NULL, 1, arg1);
}

s32 sceCdStSeekF(u32 arg0) {
    return sceCdStream(arg0, 0, NULL, 9, &_sceCdStRMode);
}

s32 sceCdStSeek(u32 arg0) {
    return sceCdStream(arg0, 0, NULL, 4, &_sceCdStRMode);
}

s32 sceCdStStop(void) {
    _sceCdStreamMode = 0;
    return sceCdStream(0, 0, NULL, 3, &_sceCdStRMode);
}

s32 sceCdStRead(u32 sectors, void *buf, u32 mode, s32 *error) {
    s32 got;
    s32 n;
    s32 ret;
    s32 done;
    s32 size;

    if (_sceCdDebug > 0) {
        do {
            printf(STR_00400518, sectors, mode);
        } while (0);
    }
    /* the empty loops keep the disc's register allocation */
    do {
        got = 0;
    } while (0);
    if (_sceCdStreamMode == 0) {
        return 0;
    }
    done = 0;
    size = sectors * 0x800;
    sceSifWriteBackDCache(buf, size);
    if (mode != 0) {
        do {
            ret = sceCdStream(0, sectors - done, (u8 *)buf + done * 0x800, 2, &_sceCdStRMode);
            n = ret & 0xFFFF;
            mode = (u32)ret >> 16;
            done += n;
            if (mode != 0) {
                got = mode;
                if (_sceCdDebug > 0) {
                    printf(STR_00400548, done, n, sectors, mode);
                }
            }
        } while (done != sectors && (mode == 0 || n != 0));
        if (_sceCdDebug > 0) {
            printf(STR_00400590);
        }
        *error = got;
    } else {
        ret = sceCdStream(0, sectors, buf, 2, &_sceCdStRMode);
        mode = (u32)ret >> 16;
        done = ret & 0xFFFF;
        *error = mode;
    }
    return done;
}

s32 sceCdStPause(void) {
    _sceCdStreamMode = 0;
    if (_sceCdDebug > 0) {
        printf(STR_004005B0);
    }
    return sceCdStream(0, 0, NULL, 7, &_sceCdStRMode);
}

s32 sceCdStResume(void) {
    _sceCdStreamMode = 1;
    if (_sceCdDebug > 0) {
        printf(STR_004005C8);
    }
    return sceCdStream(0, 0, NULL, 8, &_sceCdStRMode);
}

s32 sceCdStStat(void) {
    if (_sceCdDebug > 0) {
        printf(STR_004005E0);
    }
    return sceCdStream(0, 0, NULL, 6, &_sceCdStRMode);
}

s32 sceCdStream(u32 lsn, u32 sectors, void *buf, s32 cmd, sceCdRMode *mode) {
    s32 r;

    if (_sceCdCheckNCmd(0xF) == 0) {
        return 0;
    }
    if (_sceCdDebug > 0) {
        printf(STR_004005F8);
    }
    _sceCdStreamArgs.lsn = lsn;
    _sceCdStreamArgs.sectors = sectors;
    _sceCdStreamArgs.buf = buf;
    _sceCdStreamArgs.cmd = cmd;
    if (mode != NULL) {
        _sceCdStreamArgs.mode.trycount = mode->trycount;
        _sceCdStreamArgs.mode.spindlctrl = mode->spindlctrl;
        _sceCdStreamArgs.mode.datapattern = mode->datapattern;
    }
    if (_sceCdDebug > 0) {
        printf(STR_00400610);
    }
    sceSifWriteBackDCache(&_sceCdStreamArgs, 0x14);
    if (sceSifCallRpc(&_sceCdNCmdClient, 9, 0, &_sceCdStreamArgs, 0x14, _sceCdNCmdRecvBuf, 4, NULL, NULL) < 0) {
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
