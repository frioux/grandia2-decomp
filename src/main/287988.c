#include "common.h"

extern u8 D_003F8B70[0x10];

u32 func_0028E9E8(s32, s32);
s32 func_0028EA38(s32);
void func_00288CC8(s32);
typedef struct {
    u8 pad0[0x18];
    s64 pos;
} BitStream;
typedef struct {
    u64 id;
    s32 length;
    s32 scrambling;
    s64 pts;
    s64 dts;
    s32 dataPos;
    s32 dataLen;
    s32 headerPos;
} PesHeader;
void func_0028EA80(BitStream *bs, s32 n);
extern char D_003FFD38[];
s32 func_00287988(BitStream *bs, PesHeader *h) {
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

    h->headerPos = bs->pos;
    func_0028E9E8(bs, 0x18);
    h->id = (u64)func_0028E9E8(bs, 8) << 32;
    h->length = func_0028E9E8(bs, 0x10);
    h->dts = -1;
    h->pts = -1;
    if (h->id != 0xBC00000000LL && h->id != 0xBE00000000LL && h->id != 0xBF00000000LL &&
        h->id != 0xF000000000LL && h->id != 0xF100000000LL && h->id != 0xFF00000000LL &&
        h->id != 0xF200000000LL && h->id != 0xF800000000LL) {
        func_0028E9E8(bs, 2);
        h->scrambling = func_0028E9E8(bs, 2);
        func_0028E9E8(bs, 4);
        ptsDtsFlags = func_0028E9E8(bs, 2);
        escrFlag = func_0028E9E8(bs, 1);
        flags = func_0028E9E8(bs, 4);
        extFlag = func_0028E9E8(bs, 1);
        hdrLen = func_0028E9E8(bs, 8);
        start = bs->pos;
        if (ptsDtsFlags & 2) {
            u32 a;
            u32 b;
            u32 c;
            func_0028E9E8(bs, 4);
            a = func_0028E9E8(bs, 3);
            func_0028EA38(bs);
            b = func_0028E9E8(bs, 0xF);
            func_0028EA38(bs);
            c = func_0028E9E8(bs, 0xF);
            ((void (*)(BitStream *))func_0028EA38)(bs);
            h->pts = ((u64)((a >> 2) & 1) << 32) | (u32)((a << 30) | (b << 15) | c);
        }
        if (ptsDtsFlags == 3) {
            u32 a;
            u32 b;
            u32 c;
            func_0028E9E8(bs, 4);
            a = func_0028E9E8(bs, 3);
            func_0028EA38(bs);
            b = func_0028E9E8(bs, 0xF);
            func_0028EA38(bs);
            c = func_0028E9E8(bs, 0xF);
            ((void (*)(BitStream *))func_0028EA38)(bs);
            h->dts = ((u64)((a >> 2) & 1) << 32) | (u32)((a << 30) | (b << 15) | c);
        }
        if (escrFlag == 1) {
            func_0028E9E8(bs, 0x30);
        }
        if (flags != 0) {
            func_0028E9E8(bs, D_003F8B70[flags]);
        }
        if (extFlag == 1) {
            privFlag = func_0028E9E8(bs, 1);
            packFlag = func_0028E9E8(bs, 1);
            seqFlag = func_0028E9E8(bs, 1);
            pstdFlag = func_0028E9E8(bs, 1);
            func_0028E9E8(bs, 3);
            ext2Flag = func_0028E9E8(bs, 1);
            if (privFlag == 1) {
                func_0028E9E8(bs, 0x30);
                func_0028E9E8(bs, 0x30);
                func_0028E9E8(bs, 0x20);
            }
            if (packFlag == 1) {
                func_00288CC8(D_003FFD38);
                return 0;
            }
            if (seqFlag == 1) {
                func_0028E9E8(bs, 0x10);
            }
            if (pstdFlag == 1) {
                func_0028E9E8(bs, 0x10);
            }
            if (ext2Flag == 1) {
                func_0028EA38(bs);
                n = func_0028E9E8(bs, 7);
                for (i = 0; i < n; i++) {
                    func_0028E9E8(bs, 8);
                }
            }
        }
        skip0 = hdrLen - (s32)((bs->pos - start) >> 3);
        if (skip0 != 0) {
            func_0028EA80(bs, skip0);
        }
        len = h->length - hdrLen;
        skip = len - 3;
        h->dataLen = skip;
        h->dataPos = bs->pos;
        if (h->id == 0xBD00000000LL) {
            h->id |= func_0028E9E8(bs, 0x20);
            skip = len - 7;
        }
        if (skip != 0) {
            func_0028EA80(bs, skip);
        }
    } else if (h->id == 0xBC00000000LL || h->id == 0xBF00000000LL || h->id == 0xF000000000LL ||
            h->id == 0xF100000000LL || h->id == 0xFF00000000LL || h->id == 0xF200000000LL ||
            h->id == 0xF800000000LL) {
        len = h->length;
        if (h->id == 0xBF00000000LL) {
            len -= 4;
            h->id |= func_0028E9E8(bs, 0x20);
        }
        if (len != 0) {
            func_0028EA80(bs, len);
        }
    } else if (h->id == 0xBE00000000LL) {
        if (h->length != 0) {
            func_0028EA80(bs, h->length);
        }
    }
    return 1;
}
