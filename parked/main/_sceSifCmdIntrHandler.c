/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 280: registers of the packet pointer and of the handler function. */
#include "common.h"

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
    u32 opt;
} Header;

extern CmdData _sceSifCmdData;
extern void iSifSetDChain(void);

s32 _sceSifCmdIntrHandler(void) {
    s128 packet[7];
    s128 *source;
    s128 *copy;
    s32 size;
    s32 i;
    Handler *handler;
    CmdData *data = &_sceSifCmdData;

    __asm__ volatile("ei");
    {
        volatile Header *p = (volatile Header *) data->packet;

        size = p->psize;
        if (size == 0) {
            return 0;
        }
        size = (size + 0xF) / 16;
        p->psize = 0;
        source = (s128 *) p;
    }
    copy = packet;
    for (i = 0; i < size; i++) {
        *copy++ = *source++;
    }
    iSifSetDChain();
    if (((volatile Header *) packet)->code < 0) {
        s32 code = ((volatile Header *) packet)->code & 0x7FFFFFFF;

        if (code < data->systemCount) {
            handler = &data->system[code];
            if (handler->function != 0) {
                handler->function(packet, handler->data);
            }
        }
    } else {
        s32 code = ((volatile Header *) packet)->code;

        if (code < data->userCount) {
            handler = &data->user[code];
            if (handler->function != 0) {
                handler->function(packet, handler->data);
            }
        }
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
