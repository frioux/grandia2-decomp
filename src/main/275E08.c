#include "common.h"
/* G: 8 */

typedef struct SndIopStrmRing {
    s16 stat;
    s16 secNum;
    s16 getOfs;
    s16 bufOfs;
    s16 bufLen;
    u16 dummy;
    s32 readLen;
    s32 bufAdr;
    s32 reqLen;
    s32 lsn;
    s32 unk1C;
} SndIopStrmRing;

typedef struct SndIopStrmInfo {
    s8 state;
    u8 pad1[3];
    s32 length;
} SndIopStrmInfo;

typedef struct SndIopStatus {
    u8 pad0[0xC];
    s16 batchSeq;
    s16 doneSeq;
    s32 driveUnk10;
    u8 pad14[8];
    s16 driveUnk1C;
    u8 pad1E[2];
    s32 driveStat;
    u8 pad24[4];
    s32 driveUnk28;
    s32 movieState;
    s8 bankState[16];
    SndIopStrmInfo strmInfo[2];
    s32 ready;
    u8 pad54[4];
    u8 unk58[0x28];
    SndIopStrmRing strm[4];
} SndIopStatus;
extern SndIopStatus *sndIopStatus;

typedef struct sceSifDmaData {
    u32 data;
    u32 addr;
    u32 size;
    u32 mode;
} sceSifDmaData;
u32 SifSetDma(sceSifDmaData *sdd, s32 len);
extern s16 sndStrmUploadSeq;
extern s16 sndStrmUploadDmaId;
extern s32 sndStrmUploadSlot;
extern s32 sndStrmUploadCount;
extern s32 sndStrmUploadRemain;
extern u8 *sndStrmUploadSrc2;
extern sceSifDmaData sndStrmUploadDmaDesc;
extern s16 sndIopCmdSeq;
extern s32 iopCommand(s16 command, s32 a, s32 b, s32 c);
extern s32 SifDmaStat(s32 id);
s32 fsPumpWrite();
s32 fsWrite(s32, s32, s32);
extern s32 sndStrmUploadLastOfs;
s32 fsWrite(s32 arg0, s32 arg1, s32 arg2) {
    s32 d;
    s16 a1;
    s16 a3;
    s32 n;

    d = sndIopStatus->doneSeq - sndStrmUploadSeq;
    if (d < -0x7FFF) {
        d += 0x10000;
    }
    if (d < 0) {
        return -0xA;
    }
    if (fsPumpWrite(sndStrmUploadSeq) != 0) {
        return -1;
    }
    if (sndStrmUploadSeq == 0) {
        return -0xB;
    }
    a1 = sndIopStatus->strm[arg0].bufOfs;
    if (sndStrmUploadLastOfs == a1) {
        return -0xC;
    }
    a3 = sndIopStatus->strm[arg0].bufLen;
    sndStrmUploadSeq = 0;
    n = sndIopStatus->strm[arg0].secNum + arg2;
    if (a3 < n) {
        return -3;
    }
    n = a3 - a1;
    sndStrmUploadDmaDesc.data = arg1;
    sndStrmUploadLastOfs = a1;
    sndStrmUploadRemain = 0;
    sndStrmUploadDmaDesc.addr = sndIopStatus->strm[arg0].bufAdr + (a1 << 11);
    if (n < arg2) {
        arg2 -= n;
        sndStrmUploadSrc2 = (u8 *)(arg1 + (n << 11));
        sndStrmUploadRemain = arg2;
    }
    sndStrmUploadDmaDesc.size = arg2 << 11;
    sndStrmUploadDmaDesc.mode = 0;
    sndStrmUploadDmaId = SifSetDma(&sndStrmUploadDmaDesc, 1);
    if (sndStrmUploadDmaId == 0) {
        return -2;
    }
    sndStrmUploadSlot = arg0;
    sndStrmUploadCount = arg2;
    return arg2;
}

s32 fsPumpWrite() {
    if (sndStrmUploadRemain > 0) {
        if (sndStrmUploadDmaId != 0) {
            if (SifDmaStat(sndStrmUploadDmaId) < 0) {
                if (iopCommand(0x160, sndStrmUploadSlot, sndStrmUploadCount, 0) <= 0) {
                    return -3;
                }
                sndStrmUploadDmaDesc.data = (u32) sndStrmUploadSrc2;
                sndStrmUploadSeq = sndIopCmdSeq;
                sndStrmUploadDmaDesc.addr = sndIopStatus->strm[sndStrmUploadSlot].bufAdr;
                sndStrmUploadDmaDesc.size = sndStrmUploadRemain << 11;
                sndStrmUploadDmaDesc.mode = 0;
                sndStrmUploadDmaId = SifSetDma(&sndStrmUploadDmaDesc, 1);
                if (sndStrmUploadDmaId == 0) {
                    return -2;
                }
                sndStrmUploadRemain = 0;
                sndStrmUploadCount = 0;
            }
        }
    } else {
        if (sndStrmUploadDmaId == 0) {
            return 0;
        }
        if (SifDmaStat(sndStrmUploadDmaId) >= 0) {
            return 1;
        }
        if (iopCommand(0x160, sndStrmUploadSlot, sndStrmUploadCount, 0) <= 0) {
            return -4;
        }
        sndStrmUploadDmaId = 0;
        sndStrmUploadSeq = sndIopCmdSeq;
        return 0;
    }
    return 1;
}
