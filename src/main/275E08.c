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
extern SndIopStatus *D_004017A0;

typedef struct sceSifDmaData {
    u32 data;
    u32 addr;
    u32 size;
    u32 mode;
} sceSifDmaData;
u32 SifSetDma(sceSifDmaData *sdd, s32 len);
extern s16 D_004017C2;
extern s16 D_004017C4;
extern s32 D_004017C8;
extern s32 D_004017CC;
extern s32 D_004017D0;
extern u8 *D_004017E0;
extern sceSifDmaData D_003F2BA0;
extern s16 D_00401784;
extern s32 iopCommand(s16 command, s32 a, s32 b, s32 c);
extern s32 SifDmaStat(s32 id);
s32 fsPumpWrite();
s32 fsWrite(s32, s32, s32);
extern s32 D_004017D4;
s32 fsWrite(s32 arg0, s32 arg1, s32 arg2) {
    s32 d;
    s16 a1;
    s16 a3;
    s32 n;

    d = D_004017A0->doneSeq - D_004017C2;
    if (d < -0x7FFF) {
        d += 0x10000;
    }
    if (d < 0) {
        return -0xA;
    }
    if (fsPumpWrite(D_004017C2) != 0) {
        return -1;
    }
    if (D_004017C2 == 0) {
        return -0xB;
    }
    a1 = D_004017A0->strm[arg0].bufOfs;
    if (D_004017D4 == a1) {
        return -0xC;
    }
    a3 = D_004017A0->strm[arg0].bufLen;
    D_004017C2 = 0;
    n = D_004017A0->strm[arg0].secNum + arg2;
    if (a3 < n) {
        return -3;
    }
    n = a3 - a1;
    D_003F2BA0.data = arg1;
    D_004017D4 = a1;
    D_004017D0 = 0;
    D_003F2BA0.addr = D_004017A0->strm[arg0].bufAdr + (a1 << 11);
    if (n < arg2) {
        arg2 -= n;
        D_004017E0 = (u8 *)(arg1 + (n << 11));
        D_004017D0 = arg2;
    }
    D_003F2BA0.size = arg2 << 11;
    D_003F2BA0.mode = 0;
    D_004017C4 = SifSetDma(&D_003F2BA0, 1);
    if (D_004017C4 == 0) {
        return -2;
    }
    D_004017C8 = arg0;
    D_004017CC = arg2;
    return arg2;
}

s32 fsPumpWrite() {
    if (D_004017D0 > 0) {
        if (D_004017C4 != 0) {
            if (SifDmaStat(D_004017C4) < 0) {
                if (iopCommand(0x160, D_004017C8, D_004017CC, 0) <= 0) {
                    return -3;
                }
                D_003F2BA0.data = (u32) D_004017E0;
                D_004017C2 = D_00401784;
                D_003F2BA0.addr = D_004017A0->strm[D_004017C8].bufAdr;
                D_003F2BA0.size = D_004017D0 << 11;
                D_003F2BA0.mode = 0;
                D_004017C4 = SifSetDma(&D_003F2BA0, 1);
                if (D_004017C4 == 0) {
                    return -2;
                }
                D_004017D0 = 0;
                D_004017CC = 0;
            }
        }
    } else {
        if (D_004017C4 == 0) {
            return 0;
        }
        if (SifDmaStat(D_004017C4) >= 0) {
            return 1;
        }
        if (iopCommand(0x160, D_004017C8, D_004017CC, 0) <= 0) {
            return -4;
        }
        D_004017C4 = 0;
        D_004017C2 = D_00401784;
        return 0;
    }
    return 1;
}
