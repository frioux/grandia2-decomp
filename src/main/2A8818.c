/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    s32 n0;
    s32 n1;
    u8 *dst0;
    u8 *dst1;
    u8 buf0[0x40];
    u8 buf1[0x40];
} Xfer;
void _sceFsReadIntr(s32 *arg0) {
    Xfer *p;
    s32 i;
    u8 *d;
    p = (Xfer *)(*arg0 | 0x20000000);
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
}

typedef struct {
    s32 fd;
    s32 flags;
    s32 unk8[2];
} FileSlot;

typedef struct {
    s32 fd;
    void *buf;
    s32 size;
    void *edges;
} ReadArgs;

typedef struct {
    s32 fd;
    void *buf;
    s32 size;
    s32 head;       /* bytes before the first 16-byte boundary */
    u8 data[0x10];
} WriteArgs;

typedef struct {
    u8 bytes[0x400];
} Block;

typedef struct {
    s32 fd;
    s32 cmd;
    Block data;
} IoctlArgs;

typedef struct {
    void *edges;
    s32 sema;
} ReadDone;

extern s32 _sceFsInitDone;
extern s32 _sceFsSema;
extern ReadArgs _sceFsSendBuf;
extern s32 _sceFsRecvBuf[];
extern u8 _sceFsReadEdges[];
extern u8 _sceFsClient[];
extern ReadDone _sceFsReadDone;
extern void _sceFsIntr(void);
extern s32 sceFsInit(void);
extern FileSlot *_sceFsGetFd(u32);
extern s32 _sceFsLock(s32, s32);
extern void _sceFsUnlock(void);
extern void sceSifWriteBackDCache(void *, s32);
extern s32 sceSifCheckStatRpc(void *);
extern s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 sceRead(s32 handle, void *buf, s32 size) {
    ReadArgs *args = &_sceFsSendBuf;
    s32 nowait = 0;
    FileSlot *slot = _sceFsGetFd(handle);
    s32 result;
    if (_sceFsInitDone == 0) {
        return -1;
    }
    if (_sceFsLock(2, slot->flags) != 0) {
        return -0x10;
    }
    if ((slot == 0) || (slot->flags == 0)) {
        _sceFsUnlock();
        return -9;
    }
    _sceFsReadDone.sema = -1;
    _sceFsReadDone.edges = _sceFsReadEdges;
    _sceFsSendBuf.fd = slot->fd;
    args->buf = buf;
    args->size = size;
    do {
    } while (0);
    args->edges = _sceFsReadEdges;
    if (slot->flags & 0x8000) {
        nowait = 1;
        _sceFsReadDone.sema = _sceFsSema;
    }
    if (!(slot->flags & 0x20000000)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(_sceFsReadEdges, 0x90);
    sceSifWriteBackDCache(args, 0x10);
    if (sceSifCallRpc(_sceFsClient, 2, nowait, args, 0x10, _sceFsRecvBuf, 4, _sceFsReadIntr, &_sceFsReadDone) < 0) {
        _sceFsUnlock();
        return -1;
    }
    if (slot->flags & 0x8000) {
        return 0;
    }
    result = *((s32 *) (((u32) _sceFsRecvBuf) | 0x20000000));
    _sceFsUnlock();
    return result;
}

s32 sceWrite(s32 handle, u32 buf, s32 size) {
    WriteArgs *args = (WriteArgs *) &_sceFsSendBuf;
    s32 nowait = 0;
    s32 sema = -1;
    FileSlot *slot = _sceFsGetFd(handle);
    s32 result;
    s32 head;
    s32 i;

    if (_sceFsInitDone == 0) {
        return -1;
    }
    if (_sceFsLock(3, slot->flags) != 0) {
        return -0x10;
    }
    if (slot == 0 || slot->flags == 0) {
        _sceFsUnlock();
        return -9;
    }
    _sceFsSendBuf.fd = slot->fd;
    args->size = size;
    args->buf = (void *) buf;
    if ((buf & 0xF) == 0) {
        head = 0;
    } else {
        u32 end = buf - 0x10;
        head = (buf >> 4) * 0x10 - end;
    }
    if (size < head) {
        head = size;
    }
    if (slot->flags & 0x8000) {
        nowait = 1;
        sema = _sceFsSema;
    }
    if (!(slot->flags & 0x20000000)) {
        sceSifWriteBackDCache((void *) buf, size);
    }
    buf |= 0x20000000;
    args->head = head;
    for (i = 0; i < head; i++) {
        args->data[i] = *(u8 *) (buf + i);
    }
    if (sceSifCallRpc(_sceFsClient, 3, nowait, &_sceFsSendBuf, 0x20, _sceFsRecvBuf, 4, _sceFsIntr, (void *) sema) < 0) {
        _sceFsUnlock();
        return -1;
    }
    if (slot->flags & 0x8000) {
        return 0;
    }
    result = *(s32 *) ((u32) _sceFsRecvBuf | 0x20000000);
    _sceFsUnlock();
    return result;
}

s32 sceIoctl(s32 handle, s32 cmd, void *arg) {
    IoctlArgs *args = (IoctlArgs *) &_sceFsSendBuf;
    s32 nowait = 0;
    s32 sema = -1;
    FileSlot *slot = _sceFsGetFd(handle);
    s32 result;

    if (_sceFsInitDone == 0) {
        sceFsInit();
    }
    if (cmd != 1 && _sceFsLock(5, slot->flags) != 0) {
        return -0x10;
    }
    if (slot == 0 || slot->flags == 0) {
        if (cmd != 1) {
            _sceFsUnlock();
        }
        return -9;
    }
    if (cmd == 1) {
        if (sceSifCheckStatRpc(_sceFsClient) == 0) {
            *(s32 *) arg = 0;
        } else {
            *(s32 *) arg = cmd;
        }
        return 0;
    }
    args->fd = slot->fd;
    args->cmd = cmd;
    args->data = *(Block *) arg;
    if (slot->flags & 0x8000) {
        nowait = 1;
        sema = _sceFsSema;
    }
    if (sceSifCallRpc(_sceFsClient, 5, nowait, &_sceFsSendBuf, 0x408, _sceFsRecvBuf, 4, _sceFsIntr, (void *) sema) < 0) {
        _sceFsUnlock();
        return -1;
    }
    if (slot->flags & 0x8000) {
        return 0;
    }
    result = *(s32 *) ((u32) _sceFsRecvBuf | 0x20000000);
    _sceFsUnlock();
    return result;
}
