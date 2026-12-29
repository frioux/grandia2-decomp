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
void func_002A8818(s32 *arg0) {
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
extern s32 D_003FA748;
extern ReadArgs _sceFsSendBuf;
extern s32 _sceFsRecvBuf[];
extern u8 D_0114C500[];
extern u8 _sceFsClient[];
extern ReadDone D_0114C6C0;
extern void func_002A8220(void);
extern s32 sceFsInit(void);
extern FileSlot *func_002A81D8(u32);
extern s32 func_002A8210(s32, s32);
extern void func_002A8218(void);
extern void sceSifWriteBackDCache(void *, s32);
extern s32 sceSifCheckStatRpc(void *);
extern s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 func_002A88B0(s32 handle, void *buf, s32 size) {
    ReadArgs *args = &_sceFsSendBuf;
    s32 nowait = 0;
    FileSlot *slot = func_002A81D8(handle);
    s32 result;
    if (_sceFsInitDone == 0) {
        return -1;
    }
    if (func_002A8210(2, slot->flags) != 0) {
        return -0x10;
    }
    if ((slot == 0) || (slot->flags == 0)) {
        func_002A8218();
        return -9;
    }
    D_0114C6C0.sema = -1;
    D_0114C6C0.edges = D_0114C500;
    _sceFsSendBuf.fd = slot->fd;
    args->buf = buf;
    args->size = size;
    do {
    } while (0);
    args->edges = D_0114C500;
    if (slot->flags & 0x8000) {
        nowait = 1;
        D_0114C6C0.sema = D_003FA748;
    }
    if (!(slot->flags & 0x20000000)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(D_0114C500, 0x90);
    sceSifWriteBackDCache(args, 0x10);
    if (sceSifCallRpc(_sceFsClient, 2, nowait, args, 0x10, _sceFsRecvBuf, 4, func_002A8818, &D_0114C6C0) < 0) {
        func_002A8218();
        return -1;
    }
    if (slot->flags & 0x8000) {
        return 0;
    }
    result = *((s32 *) (((u32) _sceFsRecvBuf) | 0x20000000));
    func_002A8218();
    return result;
}

s32 func_002A8A58(s32 handle, u32 buf, s32 size) {
    WriteArgs *args = (WriteArgs *) &_sceFsSendBuf;
    s32 nowait = 0;
    s32 sema = -1;
    FileSlot *slot = func_002A81D8(handle);
    s32 result;
    s32 head;
    s32 i;

    if (_sceFsInitDone == 0) {
        return -1;
    }
    if (func_002A8210(3, slot->flags) != 0) {
        return -0x10;
    }
    if (slot == 0 || slot->flags == 0) {
        func_002A8218();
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
        sema = D_003FA748;
    }
    if (!(slot->flags & 0x20000000)) {
        sceSifWriteBackDCache((void *) buf, size);
    }
    buf |= 0x20000000;
    args->head = head;
    for (i = 0; i < head; i++) {
        args->data[i] = *(u8 *) (buf + i);
    }
    if (sceSifCallRpc(_sceFsClient, 3, nowait, &_sceFsSendBuf, 0x20, _sceFsRecvBuf, 4, func_002A8220, (void *) sema) < 0) {
        func_002A8218();
        return -1;
    }
    if (slot->flags & 0x8000) {
        return 0;
    }
    result = *(s32 *) ((u32) _sceFsRecvBuf | 0x20000000);
    func_002A8218();
    return result;
}

s32 func_002A8C40(s32 handle, s32 cmd, void *arg) {
    IoctlArgs *args = (IoctlArgs *) &_sceFsSendBuf;
    s32 nowait = 0;
    s32 sema = -1;
    FileSlot *slot = func_002A81D8(handle);
    s32 result;

    if (_sceFsInitDone == 0) {
        sceFsInit();
    }
    if (cmd != 1 && func_002A8210(5, slot->flags) != 0) {
        return -0x10;
    }
    if (slot == 0 || slot->flags == 0) {
        if (cmd != 1) {
            func_002A8218();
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
        sema = D_003FA748;
    }
    if (sceSifCallRpc(_sceFsClient, 5, nowait, &_sceFsSendBuf, 0x408, _sceFsRecvBuf, 4, func_002A8220, (void *) sema) < 0) {
        func_002A8218();
        return -1;
    }
    if (slot->flags & 0x8000) {
        return 0;
    }
    result = *(s32 *) ((u32) _sceFsRecvBuf | 0x20000000);
    func_002A8218();
    return result;
}
