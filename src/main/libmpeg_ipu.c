/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libmpeg: commands to the IPU and reading its bit stream; the slice header. */
#include "common.h"
#include "sce_mpeg.h"

extern s32 _sceMpegBitsStale;
extern s32 _sceMpegIpuCmdInvalidatesBfr[16];
void _sceMpegCallNodata(s32);
extern u32 _sceMpegBfr;
extern s32 _sceMpegIncnt;
extern s32 Fault_Flag;
extern void _extraBitInformation();
extern u32 quantizer_scale_code;
extern u32 intra_slice;

void _sceMpegIpuCmd(u32 arg0) {
    *(volatile u32 *)0x10002000 = arg0;
    _sceMpegBitsStale = _sceMpegIpuCmdInvalidatesBfr[arg0 >> 28];
}

void _sceMpegIpuWait(void) {
    s32 i = 0;

    while ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        if (i++ > 5000) {
            _sceMpegCallNodata((s32)_sceMpegCurMp);
            i = 0;
        }
    }
}

s64 _sceMpegIpuReadCmd(void) {
    s32 n;
    s64 v;

    n = 0;
    while ((v = *(volatile s64 *)0x10002000) < 0) {
        if (*(volatile s32 *)0x10002010 & 0x4000) {
            break;
        }
        if (n++ > 5000) {
            _sceMpegCallNodata((s32)_sceMpegCurMp);
            n = 0;
        }
    }
    return v;
}

static inline void ipu_wait(void) {
    s32 i = 0;

    while ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        if (i++ > 5000) {
            _sceMpegCallNodata((s32)_sceMpegCurMp);
            i = 0;
        }
    }
}

s32 _sceMpegIpuVdec(s32 tbl) {
    s32 i = 0;
    s32 c;
    s64 r, top;
    u32 bp;

    ipu_wait();
    c = (tbl << 26) | 0x30000000;
    *(volatile s32 *)0x10002000 = c;
    _sceMpegBitsStale = _sceMpegIpuCmdInvalidatesBfr[c >> 28];
    while ((r = *(volatile s64 *)0x10002000) < 0) {
        if (i++ > 5000) {
            i = 0;
            _sceMpegCallNodata((s32)_sceMpegCurMp);
        }
    }
    bp = *(volatile u32 *)0x10002020;
    top = *(s64 *)0x10002030;
    _sceMpegBfr = top;
    if (top < 0) {
        _sceMpegIncnt = -(bp & 0x1F) & 0x1F;
    } else {
        _sceMpegIncnt = 32;
    }
    Fault_Flag = (s32)r == 0;
    return (s16)r;
}

u32 _showBits(s32 n) {
    if (_sceMpegBitsStale != 0 || _sceMpegIncnt < n) {
        ipu_wait();
        *(volatile u32 *)0x10002000 = 0x40000000;
        _sceMpegBitsStale = _sceMpegIpuCmdInvalidatesBfr[4];
        _sceMpegBfr = _sceMpegIpuReadCmd();
        _sceMpegIncnt = 32;
    }
    return _sceMpegBfr >> (32 - n);
}

void _flushBuffer(u32 cmd) {
    u32 c;

    ipu_wait();
    c = cmd | 0x40000000;
    *(volatile u32 *)0x10002000 = c;
    _sceMpegBitsStale = _sceMpegIpuCmdInvalidatesBfr[c >> 28];
    _sceMpegBfr = _sceMpegIpuReadCmd();
    _sceMpegIncnt = 32;
}

s32 _getBits(s32 n) {
    u32 v, c;

    ipu_wait();
    if (_sceMpegBitsStale != 0 || _sceMpegIncnt < n) {
        *(volatile u32 *)0x10002000 = 0x40000000;
        _sceMpegBitsStale = _sceMpegIpuCmdInvalidatesBfr[4];
        _sceMpegBfr = _sceMpegIpuReadCmd();
    }
    _sceMpegIncnt = 32;
    v = _sceMpegBfr >> (32 - n);
    c = n | 0x40000000;
    *(volatile u32 *)0x10002000 = c;
    _sceMpegBitsStale = _sceMpegIpuCmdInvalidatesBfr[c >> 28];
    _sceMpegBfr = _sceMpegIpuReadCmd();
    return v;
}

void _nextStartCode(void) {
    s32 n;

    _sceMpegIpuWait();
    n = -(*(volatile s32 *)0x10002020 & 7) & 7;
    if (n != 0) {
        _flushBuffer(n);
    }
    while (_showBits(0x18) != 1) {
        _flushBuffer(8);
    }
}

s32 _sliceHeader(void) {
    quantizer_scale_code = _getBits(5);
    if (_getBits(1) != 0) {
        intra_slice = _getBits(1);
        _flushBuffer(7);
        _extraBitInformation();
    } else {
        intra_slice = 0;
    }
    return 0;
}
