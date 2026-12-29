/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libmpeg: the demultiplexer's bit stream reader. */
#include "common.h"
#include "sce_mpeg.h"

void _sceMpegBsFlushBits(SceMpegBs *bs, s32 n);

void _sceMpegBsInit(SceMpegBs *bs, s32 arg1, s32 arg2, s32 arg3) {
    bs->pad8 = arg1;
    bs->ptr = (u8 *)arg1;
    bs->buf = 0;
    bs->bits = 0;
    bs->total = 0;
    bs->start = (u8 *)arg2;
    bs->end = (u8 *)(arg2 + arg3);
    bs->size = arg3;
    _sceMpegBsFlushBits(bs, 0);
}

volatile unsigned int _sceMpegBsShowBits(u64 *arg0, s32 arg1) {
    return (((((u64) (*arg0)) >> (0x40 - arg1)) << 0x20) >> 0x20);
}

void _sceMpegBsFlushBits(SceMpegBs *bs, s32 n) {
    bs->buf <<= n;
    bs->bits -= n;
    while (bs->bits <= 56) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->bits);
        if (bs->ptr >= bs->end)
            bs->ptr = bs->start;
        bs->bits += 8;
    }
    bs->total += n;
}

s32 _sceMpegBsGetBits(s32 arg0, s32 arg1) {
    s32 temp_s2;

    temp_s2 = _sceMpegBsShowBits((u64 *)arg0, arg1);
    _sceMpegBsFlushBits(arg0, arg1);
    return temp_s2;
}

s32 _sceMpegBsMarkerBit(s32 arg0) {
    s32 r;

    r = _sceMpegBsShowBits(arg0, 1);
    _sceMpegBsFlushBits(arg0, 1);
    return r;
}

void _sceMpegBsSkipBytes(SceMpegBs *bs, s32 n) {
    bs->buf = 0;
    bs->bits = 0;
    bs->total += n * 8;
    bs->ptr = (u8 *)(bs->pad8 + (s32)(bs->total >> 3));
    if (bs->ptr >= bs->end) {
        bs->ptr -= bs->size;
    }
    _sceMpegBsFlushBits(bs, 0);
}

u32 _sceMpegBsGetPtr(void *arg0, s32 arg1) {
    u32 var_v1;

    var_v1 = *(s32 *)((u8 *)(arg0) + 8) + (arg1 >> 3);
    if (var_v1 >= (u32) *(u32 *)((u8 *)(arg0) + 0x24)) {
        var_v1 -= *(s32 *)((u8 *)(arg0) + 0x28);
    }
    return var_v1;
}
