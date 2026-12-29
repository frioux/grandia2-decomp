/* libmc: the memory card library. */
/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"
#include "sce_mc.h"

typedef struct {
    s32 n0;
    s32 n1;
    u8 *dst0;
    u8 *dst1;
    u8 buf0[0x40];
    u8 buf1[0x40];
} Xfer;

typedef struct {
    u8 create[8];
    u8 modify[8];
    u32 size;
    u16 attr;
    u16 reserve1;
    u32 reserve2;
    u32 pdaAplNo;
    char name[32];
} McDir;

extern sceSifClientData _sceMcClient;
extern McParam _sceMcCmdArg;
extern McRecv _sceMcRecvBuf;
void printf(const char *, ...);
void sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 _sceMcCmdNo;
extern McName _sceMcCmdName;
char *strncpy(char *, const char *, u32);
extern u8 _sceMcRecvInfoBuf[];
void sceSifWriteBackDCache(void *, s32);
void FlushCache(s32);
s32 sceSifCheckStatRpc(sceSifClientData *);
extern s32 *_sceMcGetInfoType;
extern s32 *_sceMcGetInfoFree;
extern s32 *_sceMcGetInfoFormat;
extern u32 strlen(s32);
extern s32 memcpy(s32, s32, u32);
extern char _sceMcCurDirBuf[];
extern McDir _sceMcFileInfoBuf;

s32 sceMcInit(void) {
    s32 i;
    s32 r;

    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&_sceMcClient, 0x80000400, 0) < 0) {
            printf(STR_00400628);
            while (1) {
            }
        }
        if (_sceMcClient.serve != 0) {
            break;
        }
        for (i = 0x100000; i != 0; i--) {
        }
    }
    r = sceSifCallRpc(&_sceMcClient, 0xFE, 0, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 0xC, NULL, NULL);
    if (r < 0) {
        _sceMcClient.serve = 0;
        return r - 100;
    }
    if (_sceMcRecvBuf.mcservVersion < 0x20A) {
        printf(STR_00400640);
        _sceMcClient.serve = 0;
        return -120;
    }
    if (_sceMcRecvBuf.mcmanVersion < 0x20E) {
        printf(STR_00400668);
        _sceMcClient.serve = 0;
        return -121;
    }
    return _sceMcRecvBuf.result;
}

s32 *_sceMcGetRpcClient(s32 **arg0, s32 **arg1) {
    *arg0 = &_sceMcRecvBuf;
    *arg1 = &_sceMcCmdNo;
    return &_sceMcClient;
}

s32 sceMcChangeThreadPriority(s32 arg0) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.origin = arg0;
    ret = sceSifCallRpc(&_sceMcClient, 0x14, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 0x14;
    }
    return ret;
}

s32 sceMcGetSlotMax(s32 port) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return -100 - _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.port = port;
    ret = sceSifCallRpc(&_sceMcClient, 0x15, 0, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        return _sceMcRecvBuf.result;
    }
    return ret;
}

s32 sceMcOpen(s32 port, s32 slot, const char *name, s32 mode) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    strncpy(_sceMcCmdName.name, name, 0x3FF);
    _sceMcCmdName.port = port;
    _sceMcCmdName.flags = mode;
    _sceMcCmdName.slot = slot;
    _sceMcCmdName.name[0x3FF] = 0;
    ret = sceSifCallRpc(&_sceMcClient, 2, 1, &_sceMcCmdName, 0x414, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 2;
    }
    return ret;
}

s32 sceMcMkdir(s32 a0, s32 a1, s32 a2) {
    s32 temp_v0;

    temp_v0 = sceMcOpen(a0, a1, a2, 0x40);
    if (temp_v0 == 0) {
        _sceMcCmdNo = 0xB;
    }
    return temp_v0;
}

s32 sceMcClose(s32 fd) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.fd = fd;
    ret = sceSifCallRpc(&_sceMcClient, 3, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 3;
    }
    return ret;
}

s32 sceMcSeek(s32 fd, s32 offset, s32 origin) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.fd = fd;
    _sceMcCmdArg.offset = offset;
    _sceMcCmdArg.origin = origin;
    ret = sceSifCallRpc(&_sceMcClient, 4, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 4;
    }
    return ret;
}

void _sceMcReadFixAlign(s32 arg0) {
    Xfer *p;
    s32 i;
    u8 *d;

    p = (Xfer *)(arg0 | 0x20000000);
    if (p->n0 != 0) {
        d = p->dst0;
        for (i = 0; i < p->n0; i++) {
            *d++ = p->buf0[i];
        }
    }
    if (p->n1 != 0) {
        d = p->dst1;
        for (i = 0; i < p->n1; i++) {
            *d++ = p->buf1[i];
        }
    }
}

s32 sceMcRead(s32 fd, void *buf, s32 size) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.fd = fd;
    _sceMcCmdArg.buffer = buf;
    _sceMcCmdArg.size = size;
    _sceMcCmdArg.param = _sceMcRecvInfoBuf;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(_sceMcRecvInfoBuf, 0xC0);
    ret = sceSifCallRpc(&_sceMcClient, 5, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, _sceMcReadFixAlign, _sceMcRecvInfoBuf);
    if (ret == 0) {
        _sceMcCmdNo = 5;
    }
    return ret;
}

s32 sceMcWrite(s32 fd, u8 *buf, s32 size) {
    s32 ret;
    s32 n;
    u32 i;
    u32 a;
    u32 b;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.fd = fd;
    if (size <= 16) {
        _sceMcCmdArg.origin = size;
        _sceMcCmdArg.size = 0;
        _sceMcCmdArg.buffer = 0;
    } else {
        a = (u32)(buf - 1) & ~0xF;
        b = (u32)buf - 16;
        n = a - b;
        _sceMcCmdArg.buffer = buf + n;
        _sceMcCmdArg.size = size - n;
        do {
        } while (0);
        _sceMcCmdArg.origin = n;
    }
    for (i = 0; i < _sceMcCmdArg.origin; i++) {
        _sceMcCmdArg.data[i] = buf[i];
    }
    FlushCache(0);
    ret = sceSifCallRpc(&_sceMcClient, 6, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 6;
    }
    return ret;
}

s32 sceMcSync(s32 mode, s32 *cmd, s32 *result) {
    s32 r;
    s32 i;

    if (_sceMcCmdNo == 0) {
        return -1;
    }
    r = sceSifCheckStatRpc(&_sceMcClient);
    if (mode == 0 && r != 0) {
        while (sceSifCheckStatRpc(&_sceMcClient) != 0) {
            for (i = 100000; i != 0; i--) {
            }
        }
        r = 0;
    }
    r = (r == 0);
    if (cmd != NULL) {
        *cmd = _sceMcCmdNo;
    }
    if (r) {
        _sceMcCmdNo = 0;
        if (result != NULL) {
            *result = _sceMcRecvBuf.result;
        }
    }
    return r;
}

void _sceMcGetInfoApdx(s32 arg0) {
    s32 *temp_a1;
    s32 *temp_v1;
    s32 *temp_v1_2;
    s32 temp_a0;
    temp_a1 = _sceMcGetInfoType;
    temp_a0 = arg0 | 0x20000000;
    if (temp_a1 != 0) {
        *temp_a1 = *((s32 *) (((u8 *) temp_a0) + 0));
    }
    temp_v1 = _sceMcGetInfoFree;
    if (temp_v1 != 0) {
        *temp_v1 = *((s32 *) (((u8 *) temp_a0) + 4));
    }
    temp_v1_2 = _sceMcGetInfoFormat;
    if (temp_v1_2 != 0) {
        *temp_v1_2 = *((s32 *) (((u8 *) temp_a0) + 0x90));
    }
}

s32 sceMcGetInfo(s32 port, s32 slot, s32 *type, s32 *free, s32 *format) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.port = port;
    _sceMcCmdArg.slot = slot;
    _sceMcCmdArg.param = _sceMcRecvInfoBuf;
    if (type != NULL) {
        _sceMcCmdArg.origin = 1;
    } else {
        _sceMcCmdArg.origin = 0;
    }
    if (free != NULL) {
        _sceMcCmdArg.offset = 1;
    } else {
        _sceMcCmdArg.offset = 0;
    }
    if (format != NULL) {
        _sceMcCmdArg.size = 1;
    } else {
        _sceMcCmdArg.size = 0;
    }
    _sceMcGetInfoType = (s32)type;
    _sceMcGetInfoFree = free;
    _sceMcGetInfoFormat = format;
    sceSifWriteBackDCache(_sceMcRecvInfoBuf, 0xC0);
    ret = sceSifCallRpc(&_sceMcClient, 1, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, _sceMcGetInfoApdx, _sceMcRecvInfoBuf);
    if (ret == 0) {
        _sceMcCmdNo = 1;
    }
    return ret;
}

s32 sceMcGetDir(s32 port, s32 slot, const char *name, s32 mode, s32 maxent, void *table) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdName.port = port;
    _sceMcCmdName.slot = slot;
    _sceMcCmdName.flags = mode;
    _sceMcCmdName.maxent = maxent;
    _sceMcCmdName.table = table;
    strncpy(_sceMcCmdName.name, name, 0x3FF);
    _sceMcCmdName.name[0x3FF] = 0;
    sceSifWriteBackDCache(table, maxent << 6);
    ret = sceSifCallRpc(&_sceMcClient, 0xD, 1, &_sceMcCmdName, 0x414, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 0xD;
    }
    return ret;
}

void _sceMcChdirApdx(s32 arg0) {
    s32 temp_s0;
    u32 var_s0;
    if (arg0 != 0) {
        temp_s0 = ((s32) (&_sceMcCurDirBuf)) | 0x20000000;
        if (strlen(temp_s0) < 0x400U) {
            var_s0 = strlen(temp_s0);
        } else {
            var_s0 = 0x3FF;
        }
        memcpy(arg0, ((s32) (&_sceMcCurDirBuf)) | 0x20000000, var_s0);
        *((u8 *) (arg0 + var_s0)) = 0;
    }
}

s32 sceMcChdir(s32 port, s32 slot, const char *name, char *cwd) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdName.port = port;
    _sceMcCmdName.table = _sceMcCurDirBuf;
    _sceMcCmdName.slot = slot;
    strncpy(_sceMcCmdName.name, name, 0x3FF);
    _sceMcCmdName.name[0x3FF] = 0;
    sceSifWriteBackDCache(_sceMcCurDirBuf, 0x400);
    ret = sceSifCallRpc(&_sceMcClient, 0xC, 1, &_sceMcCmdName, 0x414, &_sceMcRecvBuf, 4, _sceMcChdirApdx, cwd);
    if (ret == 0) {
        _sceMcCmdNo = 0xC;
    }
    return ret;
}

s32 sceMcFormat(s32 port, s32 slot) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.port = port;
    _sceMcCmdArg.slot = slot;
    ret = sceSifCallRpc(&_sceMcClient, 0x10, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 0x10;
    }
    return ret;
}

s32 sceMcDelete(s32 port, s32 slot, const char *name) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    strncpy(_sceMcCmdName.name, name, 0x3FF);
    _sceMcCmdName.port = port;
    _sceMcCmdName.slot = slot;
    _sceMcCmdName.name[0x3FF] = 0;
    _sceMcCmdName.flags = 0;
    ret = sceSifCallRpc(&_sceMcClient, 0xF, 1, &_sceMcCmdName, 0x414, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 0xF;
    }
    return ret;
}

s32 sceMcFlush(s32 fd) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.fd = fd;
    ret = sceSifCallRpc(&_sceMcClient, 0xA, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 0xA;
    }
    return ret;
}

s32 sceMcSetFileInfo(s32 port, s32 slot, const char *name, McDir *info, u32 flags) {
    s32 ret;
    McDir *buf;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    flags &= 7;
    _sceMcCmdName.port = port;
    _sceMcCmdName.slot = slot;
    _sceMcCmdName.flags = flags;
    buf = &_sceMcFileInfoBuf;
    *buf = *info;
    _sceMcCmdName.table = buf;
    strncpy(_sceMcCmdName.name, name, 0x3FF);
    _sceMcCmdName.name[0x3FF] = 0;
    FlushCache(0);
    ret = sceSifCallRpc(&_sceMcClient, 0xE, 1, &_sceMcCmdName, 0x414, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 0xE;
    }
    return ret;
}

s32 sceMcRename(s32 port, s32 slot, const char *name, const char *newname) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdName.port = port;
    _sceMcCmdName.slot = slot;
    _sceMcCmdName.flags = 0x10;
    strncpy(_sceMcCmdName.name, name, 0x3FF);
    _sceMcCmdName.name[0x3FF] = 0;
    strncpy(_sceMcFileInfoBuf.name, newname, 0x20);
    _sceMcFileInfoBuf.name[0x1F] = 0;
    _sceMcCmdName.table = &_sceMcFileInfoBuf;
    FlushCache(0);
    ret = sceSifCallRpc(&_sceMcClient, 0xE, 1, &_sceMcCmdName, 0x414, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 0x13;
    }
    return ret;
}

s32 sceMcUnformat(s32 port, s32 slot) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.port = port;
    _sceMcCmdArg.slot = slot;
    ret = sceSifCallRpc(&_sceMcClient, 0x11, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 0x11;
    }
    return ret;
}

s32 sceMcGetEntSpace(s32 port, s32 slot, const char *name) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdName.port = port;
    _sceMcCmdName.slot = slot;
    strncpy(_sceMcCmdName.name, name, 0x3FF);
    _sceMcCmdName.name[0x3FF] = 0;
    ret = sceSifCallRpc(&_sceMcClient, 0x12, 1, &_sceMcCmdName, 0x414, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 0x12;
    }
    return ret;
}
