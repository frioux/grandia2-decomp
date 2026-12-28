#include "common.h"
/* score 120: the argument of the DMA channel enable call is loaded one instruction earlier on the disc. */

typedef struct  {
    volatile s32 count;
    u32 addr;
    u32 size;
    u32 limit;
} Transfer;
extern Transfer D_003F9580;
extern s32 D_003F9578;
extern void *_sceMpegCurMp;
extern char D_004001F8[];

void func_0028E538(void);
s32 func_002A4770(s32, void *, s32);
s32 func_002A5620(s32);
s32 func_002A55B8(s32);
s32 RemoveDmacHandler(s32, s32);
s32 _sceMpegDoCallback(void *, void *);
s32 _sceMpegError(char *);

void func_0028E5F0(u8 *data, s32 size) {
    int new_var;
    s32 rest;
    s32 id;
    s32 event[6];
    rest = size - 0x3FF;
    new_var = 0x3FF;
    D_003F9580.count = (D_003F9578 = 0);
    D_003F9580.addr = ((u32) (data + (64 * (16 * (size - new_var))))) & 0xFFFFFFF;
    D_003F9580.size = 0xFFC0;
    D_003F9580.limit = new_var;
    while ((*((volatile s32 *) 0x10002010)) < 0) {
    }
    id = func_002A4770(3, func_0028E538, 0);
    *((volatile u32 *) 0x1000E010) = 8;
    do {
    }
    while (0);
    func_002A5620(3);
    *((volatile u32 *) 0x1000B010) = ((u32) data) & 0xFFFFFFF;
    *((volatile u32 *) 0x1000B020) = rest << 6;
    *((volatile u32 *) 0x1000B000) = 0x100;
    *((volatile u32 *) 0x10002000) = (size - new_var) | 0x70000000;
    event[0] = 4;
    _sceMpegDoCallback(_sceMpegCurMp, event);
    while (D_003F9580.count < 2) {
    }
    if (D_003F9578 != 0) {
        _sceMpegError(D_004001F8);
    }
    while ((*((volatile s32 *) 0x10002010)) < 0) {
    }
    func_002A55B8(3);
    RemoveDmacHandler(3, id);
}
