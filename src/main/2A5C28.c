/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _sceSioPrintf(s32, ...);
s32 sceDeci2ExRecv(s32, s32, u16);
s32 sceDeci2ExSend(s32, s32, u16);
typedef struct {
    u8 pad[0xC];
    u8 *out;
} Sink;
typedef struct {
    volatile s32 fd;
    volatile s32 remain;
    volatile u32 count;
    volatile s32 active;
    u8 *ptr;
    u8 *buf;
    Sink *sink;
} Stream;
void _sceTtyQueuePush(Sink *);
extern char _sceTtyPacketSizeErrStr[];
extern char _sceTtyRecvErrStr[];
extern char _sceTtySendErrFmt[];
extern char _sceTtyWlenErrFmt[];
void sceTtyHandler(s32 mode, s32 n, Stream *s) {
    s32 r2;
    u16 *hdr;

    switch (mode) {
    case 1:
    case 2:
        if (n != 0) {
            if (s->count + n > 320) {
                _sceSioPrintf(_sceTtyPacketSizeErrStr);
            }
            n = sceDeci2ExRecv(s->fd, s->count + s->buf, n);
            if (n < 0) {
                _sceSioPrintf(_sceTtyRecvErrStr);
            }
            s->count += n;
        } else {
            hdr = (u16 *)s->buf;
            for (n = 12; n < *hdr; n++) {
                *s->sink->out = s->buf[n];
                _sceTtyQueuePush(s->sink);
            }
            s->count = 0;
        }
        break;
    case 3:
        r2 = sceDeci2ExSend(s->fd, s->ptr, s->remain);
        if (r2 < 0) {
            _sceSioPrintf(_sceTtySendErrFmt, r2);
            s->active = 0;
        } else {
            s->ptr += r2;
            s->remain -= r2;
        }
        break;
    case 4:
        if (s->remain != 0) {
            _sceSioPrintf(_sceTtyWlenErrFmt, s->remain);
        }
        s->active = 0;
        break;
    }
}

typedef struct  {
    s32 unk0;
    volatile s32 count;
    u8 *rp;
} TtyQueue;
typedef struct  {
    volatile s32 socket;
    volatile s32 length;
    s32 unk8;
    volatile s32 busy;
    u8 *wbuf;
    void *rbuf;
    TtyQueue *q;
} TtyState;
extern TtyState _sceTtyState;
extern u8 _sceTtySendBuf[];
extern s32 sceDeci2ReqSend(s32, s8);
extern void sceDeci2Poll(s32);

s32 func_002A5DC0(const char *buf, s32 len) {
    s32 size = 0;
    s32 written = 0;
    u8 *packet;
    u8 *out;
    u32 status;
    if (_sceTtyState.busy != 0) {
        return -1;
    }
    do {
        asm volatile("di");
        asm volatile("sync.p");
        asm volatile("mfc0 %0, $12" : "=r"(status));
    }
    while (status & 0x10000);
    packet = (u8 *) (((u32) _sceTtySendBuf) | 0x20000000);
    _sceTtyState.wbuf = packet;
    _sceTtyState.busy = 1;
    out = packet + 0xC;
    while (0 != len--) {
        if ((*buf) == '\n') {
            *(out++) = '\r';
            if ((++size) >= 0x100) {
                break;
            }
        }
        *(out++) = *(buf++);
        written++;
        if ((++size) >= 0x100) {
            break;
        }
    }
    _sceTtyState.length = size + 0xC;
    *((u16 *) packet) = _sceTtyState.length;
    if (sceDeci2ReqSend(_sceTtyState.socket, ((s8 *) packet)[7]) < 0) {
        _sceTtyState.busy = 0;
        asm volatile("ei");
        return -1;
    }
    while (_sceTtyState.busy != 0) {
        sceDeci2Poll(_sceTtyState.socket);
    }
    asm volatile("ei");
    return written;
}
