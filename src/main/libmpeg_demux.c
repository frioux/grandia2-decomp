/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libmpeg: the PSS demultiplexer. Stream types, pack, system and PES headers. */
/* volatile in delay slots */
#include "common.h"
#include "sce_mpeg.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u8 unk10[0x8];
    u64 code;
    u8 unk20[0x8];
    u64 x28;
    u64 x30;
    s32 x38;
    s32 x3C;
    s32 x40;
    u8 unk44[0xC];
} __attribute__((aligned(8))) Hdr;

typedef struct {
    u64 id;
    s32 length;
    s32 scrambling;
    s64 pts;
    s64 dts;
    s32 dataPos;
    s32 dataLen;
    s32 headerPos;
    u8 unk2C[0x4];
} __attribute__((aligned(8))) PesHeader;

extern SceMpegStrType _sceMpegStrTypeTable[10];
u32 _sceMpegBsGetPtr(void *, s32);
s32 _sceMpegBsShowBits(u64 *, s32);
void _sceMpegBsInit(SceMpegBs *, u32, s32, s32);
u32 _sceMpegBsGetBits(s32, s32);
s32 _sceMpegBsMarkerBit(s32);
extern u8 _sceMpegPesFlagBits[0x10];
void _sceMpegBsSkipBytes(SceMpegBs *bs, s32 n);

s32 _sceMpegPackHeader(s32 arg0, Hdr *arg1);
s32 _sceMpegPesPacket(SceMpegBs *bs, PesHeader *h);
s32 _sceMpegSystemHeader(s32 arg0, void *arg1);

u64 _sceMpegStrTypeToId(u32 i, u64 v) {
    u64 r;
    u32 sh;

    r = 0;
    sh = 0;
    if (i < 10) {
        switch (_sceMpegStrTypeTable[i].mask) {
        case 0xFFFFFFFFFFULL:
            sh = 0;
            break;
        case 0xFFFF000000ULL:
            sh = 24;
            break;
        case 0xFF00000000ULL:
            sh = 32;
            break;
        }
        do {
            do {
                r = _sceMpegStrTypeTable[i].pattern | (v << sh);
            } while (0);
        } while (0);
    }
    return r;
}

s32 _sceMpegIdToStrType(u32 *arg0, s32 *arg1, u64 arg2) {
    SceMpegStrType *e;
    s32 found;
    u32 i;
    u64 m;
    u64 r;
    u64 n;

    e = _sceMpegStrTypeTable;
    found = 0;
    for (i = 0; i < 10 && found == 0; i++, e++) {
        switch (e->mask) {
        case 0xFFFFFFFFFFULL:
            m = arg2 & 0xFFFFFF0000ULL;
            if (m == e->pattern) {
                *arg0 = i;
                found = 1;
                *arg1 = arg2 & 0xFFFF;
            }
            break;
        case 0xFFFF000000ULL:
            switch (e->pattern) {
            case 0xBD20000000ULL:
                m = arg2 & 0xFFE0000000ULL;
                n = 0x1F;
                break;
            case 0xBD80000000ULL:
            case 0xBD88000000ULL:
            case 0xBD90000000ULL:
            case 0xBDA0000000ULL:
                m = arg2 & 0xFFF8000000ULL;
                n = 7;
                break;
            default:
                m = arg2 & 0xFFFF000000ULL;
                n = 0;
                break;
            }
            if (m == e->pattern) {
                *arg0 = i;
                found = 1;
                *arg1 = (arg2 >> 24) & n;
            }
            break;
        case 0xFF00000000ULL:
            if (e->pattern == 0xE000000000ULL) {
                m = arg2 & 0xF000000000ULL;
                n = 0xF;
            } else if (e->pattern == 0xC000000000ULL) {
                m = arg2 & 0xE000000000ULL;
                n = 0x1F;
            } else {
                m = arg2 & e->mask;
                n = 0;
            }
            if (m == e->pattern) {
                *arg0 = i;
                found = 1;
                *arg1 = (arg2 >> 32) & n;
            }
            break;
        }
    }
    return found;
}

s32 sceMpegDemuxPssRing(sceMpeg *mp, u32 a1, s32 size, s32 a3, s32 a4) {
    SceMpegBs bsbuf;
    Hdr hdr;
    SceMpegCbDataStr cbd;
    SceMpegBs *bs;
    Hdr *hp;
    SceMpegSys *s;
    s32 (*defFunc)(void *, void *, void *) = ((void *)0);
    void *defData = 0;
    SceMpegStrCallback *ents;
    s32 result;
    s32 ret;
    s32 i;

    ret = 1;
    hp = &hdr;
    i = 0;
    s = mp->sys;
    ents = s->strCallbacks;
    _sceMpegBsInit(&bsbuf, a1, a3, a4);
    bs = &bsbuf;
    result = 0;
    while (defFunc == ((void *)0) && i < s->strCallbackCount) {
        if (ents[i].key == 0xBDFF000000ULL) {
            defFunc = ents[i].func;
            defData = ents[i].data;
        }
        i++;
    }
    for (;;) {
        if (_sceMpegBsShowBits(bs, 32) == 0x1BA) {
            _sceMpegPackHeader(bs, hp);
        }
        while (_sceMpegBsShowBits(bs, 24) == 1 && _sceMpegBsShowBits(bs, 32) != 0x1BA &&
            _sceMpegBsShowBits(bs, 32) != 0x1B9 && (u64)bs->total < size * 8 && ret != 0) {
            _sceMpegPesPacket(bs, &hp->code);
            if (size * 8 < (u64)bs->total) {
                continue;
            }
            for (i = 0; i < s->strCallbackCount; i++) {
                if (ents[i].key == (hp->code & ents[i].mask)) {
                    cbd.type = 6;
                    cbd.header = _sceMpegBsGetPtr(bs, hp->x40);
                    cbd.data = _sceMpegBsGetPtr(bs, hp->x38);
                    cbd.len = hp->x3C;
                    cbd.pts = hp->x28;
                    cbd.dts = hp->x30;
                    ret = ents[i].func(mp, &cbd, ents[i].data);
                    break;
                }
            }
            if (i == s->strCallbackCount && defFunc != ((void *)0)) {
                cbd.type = 6;
                cbd.header = _sceMpegBsGetPtr(bs, hp->x40);
                cbd.data = _sceMpegBsGetPtr(bs, hp->x38);
                cbd.len = hp->x3C;
                cbd.pts = hp->x28;
                cbd.dts = hp->x30;
                ret = defFunc(mp, &cbd, defData);
            }
            if (ret != 0) {
                result = (u64)bs->total >> 3;
            }
        }
        if (size * 8 < (u64)bs->total || _sceMpegBsShowBits(bs, 32) != 0x1BA) {
            break;
        }
    }
    return result;
}

s32 sceMpegDemuxPss(s32 arg0, s32 arg1, s32 arg2) {
    return sceMpegDemuxPssRing(arg0, arg1, arg2, 0, -1);
}

s32 sceMpegAddStrCallback(sceMpeg *obj, u32 reg, u64 data, void *a3, void *a4) {
    SceMpegSys *s;
    SceMpegStrCallback *e;
    u64 key;
    s32 ret;
    s32 i;

    ret = 0;
    s = obj->sys;
    e = s->strCallbacks;
    key = _sceMpegStrTypeToId(reg, data);
    for (i = 0; i < s->strCallbackCount; i++) {
        if (key == e[i].key) {
            ret = (s32)e[i].func;
            break;
        }
    }
    if (i < 64) {
        s->strCallbackCount++;
        e[i].key = key;
        e[i].data = a4;
        e[i].func = a3;
        e[i].mask = _sceMpegStrTypeTable[reg].mask;
    }
    return ret;
}

s32 _sceMpegPackHeader(s32 arg0, Hdr *arg1) {
    u32 a;
    u32 b;
    u32 c;
    u32 n;
    u32 i;

    _sceMpegBsGetBits(arg0, 0x22);
    a = _sceMpegBsGetBits(arg0, 3);
    _sceMpegBsMarkerBit(arg0);
    b = _sceMpegBsGetBits(arg0, 0xF);
    _sceMpegBsMarkerBit(arg0);
    c = _sceMpegBsGetBits(arg0, 0xF);
    _sceMpegBsMarkerBit(arg0);
    arg1->unk0 = _sceMpegBsGetBits(arg0, 9);
    _sceMpegBsGetBits(arg0, 0x1E);
    n = _sceMpegBsGetBits(arg0, 3);
    arg1->unk8 = (a >> 2) & 1;
    arg1->unk4 = (a << 30) | (b << 15) | c;
    for (i = 0; i < n; i++) {
        _sceMpegBsGetBits(arg0, 8);
    }
    if (_sceMpegBsShowBits(arg0, 0x20) == 0x1BB) {
        arg1->unkC = 1;
        _sceMpegSystemHeader(arg0, arg1);
    } else {
        arg1->unkC = 0;
    }
    return 1;
}

s32 _sceMpegSystemHeader(s32 arg0, void *arg1) {
    _sceMpegBsGetBits(arg0, 0x38);
    _sceMpegBsGetBits(arg0, 0x28);
    while (_sceMpegBsShowBits(arg0, 1) == 1) {
        _sceMpegBsGetBits(arg0, 0x18);
    }
    return 1;
}

s32 _sceMpegPesPacket(SceMpegBs *bs, PesHeader *h) {
    u32 ptsDtsFlags;
    u32 escrFlag;
    u32 flags;
    u32 extFlag;
    u32 hdrLen;
    s32 start;
    u32 privFlag;
    u32 packFlag;
    u32 seqFlag;
    u32 pstdFlag;
    u32 ext2Flag;
    u32 n;
    u32 i;
    s32 len;
    s32 skip;
    s32 skip0;

    h->headerPos = bs->total;
    _sceMpegBsGetBits(bs, 0x18);
    h->id = (u64)_sceMpegBsGetBits(bs, 8) << 32;
    h->length = _sceMpegBsGetBits(bs, 0x10);
    h->dts = -1;
    h->pts = -1;
    if (h->id != 0xBC00000000LL && h->id != 0xBE00000000LL && h->id != 0xBF00000000LL &&
        h->id != 0xF000000000LL && h->id != 0xF100000000LL && h->id != 0xFF00000000LL &&
        h->id != 0xF200000000LL && h->id != 0xF800000000LL) {
        _sceMpegBsGetBits(bs, 2);
        h->scrambling = _sceMpegBsGetBits(bs, 2);
        _sceMpegBsGetBits(bs, 4);
        ptsDtsFlags = _sceMpegBsGetBits(bs, 2);
        escrFlag = _sceMpegBsGetBits(bs, 1);
        flags = _sceMpegBsGetBits(bs, 4);
        extFlag = _sceMpegBsGetBits(bs, 1);
        hdrLen = _sceMpegBsGetBits(bs, 8);
        start = bs->total;
        if (ptsDtsFlags & 2) {
            u32 a;
            u32 b;
            u32 c;
            _sceMpegBsGetBits(bs, 4);
            a = _sceMpegBsGetBits(bs, 3);
            _sceMpegBsMarkerBit(bs);
            b = _sceMpegBsGetBits(bs, 0xF);
            _sceMpegBsMarkerBit(bs);
            c = _sceMpegBsGetBits(bs, 0xF);
            ((void (*)(SceMpegBs *))_sceMpegBsMarkerBit)(bs);
            h->pts = ((u64)((a >> 2) & 1) << 32) | (u32)((a << 30) | (b << 15) | c);
        }
        if (ptsDtsFlags == 3) {
            u32 a;
            u32 b;
            u32 c;
            _sceMpegBsGetBits(bs, 4);
            a = _sceMpegBsGetBits(bs, 3);
            _sceMpegBsMarkerBit(bs);
            b = _sceMpegBsGetBits(bs, 0xF);
            _sceMpegBsMarkerBit(bs);
            c = _sceMpegBsGetBits(bs, 0xF);
            ((void (*)(SceMpegBs *))_sceMpegBsMarkerBit)(bs);
            h->dts = ((u64)((a >> 2) & 1) << 32) | (u32)((a << 30) | (b << 15) | c);
        }
        if (escrFlag == 1) {
            _sceMpegBsGetBits(bs, 0x30);
        }
        if (flags != 0) {
            _sceMpegBsGetBits(bs, _sceMpegPesFlagBits[flags]);
        }
        if (extFlag == 1) {
            privFlag = _sceMpegBsGetBits(bs, 1);
            packFlag = _sceMpegBsGetBits(bs, 1);
            seqFlag = _sceMpegBsGetBits(bs, 1);
            pstdFlag = _sceMpegBsGetBits(bs, 1);
            _sceMpegBsGetBits(bs, 3);
            ext2Flag = _sceMpegBsGetBits(bs, 1);
            if (privFlag == 1) {
                _sceMpegBsGetBits(bs, 0x30);
                _sceMpegBsGetBits(bs, 0x30);
                _sceMpegBsGetBits(bs, 0x20);
            }
            if (packFlag == 1) {
                _sceMpegError(STR_003FFD38);
                return 0;
            }
            if (seqFlag == 1) {
                _sceMpegBsGetBits(bs, 0x10);
            }
            if (pstdFlag == 1) {
                _sceMpegBsGetBits(bs, 0x10);
            }
            if (ext2Flag == 1) {
                _sceMpegBsMarkerBit(bs);
                n = _sceMpegBsGetBits(bs, 7);
                for (i = 0; i < n; i++) {
                    _sceMpegBsGetBits(bs, 8);
                }
            }
        }
        skip0 = hdrLen - (s32)((bs->total - start) >> 3);
        if (skip0 != 0) {
            _sceMpegBsSkipBytes(bs, skip0);
        }
        len = h->length - hdrLen;
        skip = len - 3;
        h->dataLen = skip;
        h->dataPos = bs->total;
        if (h->id == 0xBD00000000LL) {
            h->id |= _sceMpegBsGetBits(bs, 0x20);
            skip = len - 7;
        }
        if (skip != 0) {
            _sceMpegBsSkipBytes(bs, skip);
        }
    } else if (h->id == 0xBC00000000LL || h->id == 0xBF00000000LL || h->id == 0xF000000000LL ||
            h->id == 0xF100000000LL || h->id == 0xFF00000000LL || h->id == 0xF200000000LL ||
            h->id == 0xF800000000LL) {
        len = h->length;
        if (h->id == 0xBF00000000LL) {
            len -= 4;
            h->id |= _sceMpegBsGetBits(bs, 0x20);
        }
        if (len != 0) {
            _sceMpegBsSkipBytes(bs, len);
        }
    } else if (h->id == 0xBE00000000LL) {
        if (h->length != 0) {
            _sceMpegBsSkipBytes(bs, h->length);
        }
    }
    return 1;
}
