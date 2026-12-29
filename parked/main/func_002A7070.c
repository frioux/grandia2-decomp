/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 775: register choice in the copy of the packet and the reloads of its code word. */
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

extern CmdData D_01149E98;
extern void iSifSetDChain(void);

s32 _sceSifCmdIntrHandler(void) {
    s128 packet[7];
    s128 *source;
    s128 *copy;
    s32 size;
    s32 i;
    Handler *handler;
    CmdData *data = &D_01149E98;

    __asm__ volatile("ei");
    source = (s128 *) data->packet;
    size = ((Header *) source)->psize;
    if (size == 0) {
        return 0;
    }
    size = (size + 0xF) / 16;
    *(u8 *) source = 0;
    copy = packet;
    for (i = 0; i < size; i++) {
        *copy++ = *source++;
    }
    iSifSetDChain();
    if (((volatile Header *) packet)->code < 0) {
        s32 code = ((Header *) packet)->code & 0x7FFFFFFF;

        if (code < data->systemCount) {
            handler = &data->system[code];
            if (handler->function != 0) {
                handler->function(packet, handler->data);
            }
        }
    } else {
        if (((Header *) packet)->code < data->userCount) {
            handler = &data->user[((Header *) packet)->code];
            if (handler->function != 0) {
                handler->function(packet, handler->data);
            }
        }
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
