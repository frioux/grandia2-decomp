/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

void _sceMpegSetIpuMp1(s32 arg0) {
    *(s32 *)0x10002010 = (*(s32 *)0x10002010 & 0xFF7FFFFF) | (arg0 << 0x17);
}

static inline void DIntr(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

static inline void EIntr(void) {
    __asm__ volatile("ei");
}

#define REG(a) (*(volatile u32 *)(a))

typedef struct {
    s32 type;
    u8 pad[0x1C];
} SceMpegCbData;

extern s32 *_sceMpegCurMp;
extern u32 _sceMpegBfr;
extern s32 _sceMpegIncnt;
void _sceMpegDoCallback(s32 *, SceMpegCbData *);
void _sceMpegIpuWait(void);
void _sceMpegError(char *);

/* Waits for a block decode to end; recovers when the IPU reports an error. */
s32 _sceMpegCheckBdec(void) {
    SceMpegCbData data;
    SceMpegCbData reset;
    s32 ret;
    s64 top;
    s32 bp;
    s32 raw;

    ret = 1;
    _sceMpegIpuWait();
    while (REG(0x1000B020) != 0 && !(REG(0x10002010) & 0x4000)) {
        if (REG(0x1000B420) == 0 && !(REG(0x1000B400) & 0x100)) {
            data.type = 1;
            _sceMpegDoCallback(_sceMpegCurMp, &data);
        }
    }
    raw = REG(0x10002020);
    top = *(s64 *)0x10002030;
    _sceMpegBfr = top;
    if (top < 0) {
        bp = raw & 0x1F;
        _sceMpegIncnt = bp != 0 ? 32 - bp : 0;
    } else {
        _sceMpegIncnt = 32;
    }
    if (REG(0x10002010) & 0x4000) {
        _sceMpegError(STR_00400000);
        reset.type = 2;
        _sceMpegDoCallback(_sceMpegCurMp, &reset);
        *(volatile u32 *)0x10002010 = 0x40000000;
        reset.type = 3;
        _sceMpegDoCallback(_sceMpegCurMp, &reset);
        DIntr();
        REG(0x1000F590) = REG(0x1000F520) | 0x10000;
        REG(0x1000B000) = 0;
        REG(0x1000F590) = REG(0x1000F520) & ~0x10000;
        EIntr();
        ret = 0;
        REG(0x1000B020) = 0;
    }
    return ret;
}
