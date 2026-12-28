#include "common.h"

typedef struct {
    s32 unk0;
    volatile s32 count;
    u8 *rp;
} TtyQueue;
typedef struct {
    volatile s32 socket;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    void *wbuf;
    void *rbuf;
    TtyQueue *q;
} TtyState;
extern TtyState D_01149A90;
void func_002A5BE8(TtyQueue *);
s32 func_002A5F10(char *buf, s32 len) {
    s32 i;

    for (i = 0; i < len; i++) {
        while (D_01149A90.q->count == 0) {
        }
        buf[i] = *D_01149A90.q->rp;
        func_002A5BE8(D_01149A90.q);
        if (buf[i] == '\n' || buf[i] == '\r') {
            return i + 1;
        }
    }
    return i;
}
