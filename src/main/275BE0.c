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
extern s16 sndIopWaitSeq;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Out46;
s32 fsAvailable(u32 arg0, Out46 *arg1) {
    s32 ret;
    s32 d;

    if (arg0 >= 4U) {
        return -2;
    }
    ret = sndIopStatus->strm[arg0].secNum;
    if (sndIopWaitSeq != 0) {
        d = sndIopStatus->doneSeq - sndIopWaitSeq;
        if (d < -0x7FFF) {
            d += 0x10000;
        }
        if ((u32)d > 0x7FFF) {
            ret = 0;
        }
    }
    if (arg1 != ((void *)0)) {
        arg1->unk0 = ret;
        arg1->unk4 = 0;
        arg1->unk8 = sndIopStatus->strm[arg0].bufAdr;
        arg1->unkC = sndIopStatus->strm[arg0].bufOfs;
        arg1->unk10 = sndIopStatus->strm[arg0].bufLen;
    }
    return ret;
}
