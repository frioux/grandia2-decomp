/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

struct sceSifCmdHdr;
u32 _sceSifSendCmd(s32, s32, struct sceSifCmdHdr *, s32, void *, u32, s32);
s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 isceSifSendCmd(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return _sceSifSendCmd(arg0, 1, arg1, arg2, arg3, arg4, arg5);
}

typedef struct {
    u8 bytes[0x10];
} __attribute__((aligned(16))) Quad;

typedef struct {
    void (*function)(void *, void *);
    void *data;
} Handler;

typedef struct {
    u8 *packet;
    s32 unk4;
    s32 unk8;
    Handler *system;
    s32 systemCount;
    Handler *user;
    s32 userCount;
} CmdData;

typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    u32 dest;
    s32 code;
    void (*function)(void *, void *);
    u32 opt;
} Header;

extern CmdData _sceSifCmdData;
extern s32 iSifSetDChain(void);

s32 _sceSifCmdIntrHandler(void) {
    s128 packet[7];
    s128 *source;
    s32 n;
    s32 i;
    void (*function)(void *, void *);
    CmdData *data = &_sceSifCmdData;

    __asm__ volatile("ei");
    {
        volatile Header *p = (volatile Header *) data->packet;

        n = p->psize;
        if (n == 0) {
            return 0;
        }
        n = (n + 0xF) / 16;
        p->psize = 0;
        source = (s128 *) p;
    }
    for (i = 0; i < n; i++) {
        packet[i] = *source++;
    }
    iSifSetDChain();
    if (((volatile Header *) packet)->code < 0) {
        n = ((volatile Header *) packet)->code & 0x7FFFFFFF;

        if (n < data->systemCount) {
            function = data->system[n].function;
            if (function != 0) {
                function(packet, data->system[n].data);
            }
        }
    } else {
        n = ((volatile Header *) packet)->code;

        if (n < data->userCount) {
            function = data->user[n].function;
            if (function != 0) {
                function(packet, data->user[n].data);
            }
        }
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
