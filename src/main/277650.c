#include "common.h"
/* G: 8 */

extern s32 D_00401A1C;
extern s32 D_00401A04;
extern s32 D_00401824;
extern s32 D_00401828;
extern s32 D_0040182C;
extern s32 D_00401858;
extern s32 D_0040185C;
extern s8 sndMovieStreaming;
extern u8 D_003F3750[];
extern void movTerm(void);
extern s32 sceGsSyncPath(s32, s32);
extern s32 iopUpdate();
extern s32 func_00279E00(void);
extern void FlushCache(s32);
extern s32 iopCommand(s16, s32, s32, s32);
extern s32 fsClose(s32);
extern void func_0027C160(u8 *);
extern s32 fsDiscStatus(s32);
extern s32 sdPause(s32);

s32 movStop(void) {
    s32 i;

    if (D_00401A1C != -1) {
        if (D_0040182C != 0) {
            movTerm();
        }
        while (sceGsSyncPath(1, 0) != 0) {
        }
        iopUpdate();
        func_00279E00();
        FlushCache(0);
        iopCommand(0x310, 0, 0, 3);
        fsClose(D_00401858);
        fsClose(D_0040185C);
        if (D_00401824 != 0) {
            func_0027C160(D_003F3750);
        }
        do {
            while (sceGsSyncPath(1, 0) != 0) {
            }
            iopUpdate();
            func_00279E00();
        } while ((fsDiscStatus(0) & 0x21) != 0);
        if (D_00401828 != 0) {
            if (D_00401824 != 0) {
                sdPause(0);
            }
            D_00401828 = 0;
        }
        sndMovieStreaming = 0;
        while (sceGsSyncPath(1, 0) != 0) {
        }
        if (D_00401A04 > 0) {
            for (i = 599; i >= 0; i--) {
                iopUpdate();
                func_00279E00();
            }
        }
        return 0;
    }
    return 0;
}

/* G: 8 */

typedef struct  {
    u8 pad0[8];
    s32 frames;
} VideoDec;
typedef struct  {
    u8 data[0x180008];
    s32 size;
} Ring;
typedef struct  {
    u8 pad0[0x2C];
    s32 count;
} Display;
extern s32 D_00401A08;
extern s32 D_00401A0C;
extern s32 D_00401A20;
extern s32 D_00401A24;
extern s32 D_00401A28;
extern volatile s32 D_00401818;
extern s32 D_00401830;
extern s32 D_00401834;
extern s32 D_0040186C;
extern Display *sndIopStatus;
extern u8 movVoBuf[];
extern u8 D_0007FFFF[];
extern u8 movVideoDec[];

s32 videoDecGetState(VideoDec *);
s32 func_00278408(u8 *);
s32 func_002772D8();
s32 readBufBeginPut(Ring *, u8 **);
s32 readBufEndPut(Ring *, s32);
s32 readBufBeginGet(Ring *, u8 **);
s32 readBufEndGet(Ring *, s32);
s32 fsAvailable(s32, s32);
s32 fsStartTransfer(s32, u8 *, s32);
s32 fsPumpTransfer(s32);
s32 switchThread(void);
s32 sceMpegDemuxPssRing(VideoDec *, u8 *, s32, Ring *, s32);
s32 voBufIsFull(u8 *);
s32 func_002772E8(s32);
s32 func_0027C1D8(u8 *);
s32 videoDecFlush(VideoDec *);
s32 videoDecIsFlushed(VideoDec *);
s32 func_00277300(void);

s32 func_00277798(VideoDec *vd, Ring *ring) {
    u8 *put;
    u8 *get;
    s32 getsize;
    s32 n;
    if ((D_00401A08 >= 5) && (videoDecGetState(vd) != 3)) {
        if (D_0040186C != 0) {
            func_00278408(movVideoDec);
            D_00401A1C = 1;
            return 1;
        }
        if (((D_00401834 != 0) && (vd->frames >= 2)) && (func_002772D8() == 0)) {
            if (D_00401834 == 1) {
                if (D_00401830 != 0) {
                    if (D_00401824 != 0) {
                        sdPause(0);
                    }
                    D_00401830 = 0;
                }
            } else
                if (D_00401830 == 0) {
                if (D_00401824 != 0) {
                    sdPause(1);
                }
                D_00401830 = 1;
            }
            D_00401834 = 0;
        }
        getsize = readBufBeginPut(ring, &put);
        fsDiscStatus(0);
        if ((D_00401A04 > 0) && (getsize > 0x20000)) {
            switch (D_00401A24) {
                case 0:
                    n = fsAvailable(D_0040185C, 0);
                    if (n < 0) {
                    D_00401A1C = -0x11;
                    break;
                }
                    if (n >= 0x40) {
                    D_00401A28 = 0x40;
                    D_00401A1C = fsStartTransfer(D_0040185C, put, 0x40);
                    if (D_00401A1C == 0) {
                        D_00401A24 = 1;
                    }
                } else
                    if ((D_00401A04 <= 0x1FFFF) && ((n << 11) < getsize)) {
                    D_00401A1C = fsStartTransfer(D_0040185C, put, n);
                    if (D_00401A1C == 0) {
                        D_00401A24 = 1;
                    }
                }
                    break;
                case 1:
                    if (fsPumpTransfer(D_0040185C) == 0) {
                    n = D_00401A28 << 11;
                    readBufEndPut(ring, n);
                    D_00401A24 = 0;
                    D_00401A04 -= n;
                }
                    break;
            }
        }
        switchThread();
        getsize = readBufBeginGet(ring, &get);
        if ((getsize > 0) && (D_00401A24 == 0)) {
            n = sceMpegDemuxPssRing(vd, get, getsize, ring, ring->size);
            if (n == 0) {
                if ((++D_00401A20) > 0x27100) {
                    func_00278408(movVideoDec);
                    for (n = 0x80000; n != 0; n--) {
                    }
                    D_00401A1C = -3;
                    return 0;
                }
                if (((D_00401818 >= 2) && (D_00401828 == 0)) && ((D_00401824 == 0) || (sdPause(1) >= 0))) {
                    D_00401828 = 1;
                }
            } else {
                if (((D_00401828 != 0) && (D_00401818 == 0)) && ((D_00401824 == 0) || (sdPause(0) >= 0))) {
                    D_00401828 = 0;
                }
                D_00401A20 = 0;
            }
            readBufEndGet(ring, n);
            D_00401A08 -= n;
        } else
            if (getsize == 0) {
            if ((++D_00401A20) > 0x186A0) {
                func_00278408(movVideoDec);
                for (n = 0x80000; n != 0; n--) {
                }
                D_00401A1C = -4;
                return 0;
            }
            if (((D_00401818 >= 2) && (D_00401828 == 0)) && ((D_00401824 == 0) || (sdPause(1) >= 0))) {
                D_00401828 = 1;
            }
        }
        if (D_00401A0C == 0) {
            if (voBufIsFull(movVoBuf) != 0) {
                if (((D_00401A24 == 0) && (sndIopStatus->count >= 3)) && (getsize > 0x60000)) {
                    func_002772E8(1);
                    if (D_00401824 != 0) {
                        func_0027C1D8(D_003F3750);
                    }
                    func_00279E00();
                    D_00401A0C = 1;
                }
            }
        }
        return 1;
    }
    if ((D_00401A04 == 0) && (D_00401A08 == 0)) {
        D_00401A1C = -1;
        return 0;
    }
    do {
        if (D_00401A08 < 0x801) {
            do {
            }
            while (0);
            D_00401A1C = 0;
            if (videoDecFlush(vd) == 0) {
                yield:
                switchThread();
                return 1;
            }
            if (((D_00401A1C != (-2)) && (videoDecIsFlushed(vd) == 0)) && (videoDecGetState(vd) != 3)) {
                goto yield;
            }
            func_00277300();
            if (D_00401A24 != 0) {
                while (fsPumpTransfer(D_0040185C) == 0) {
                    while (sceGsSyncPath(1, 0) != 0) {
                    }
                    iopUpdate();
                    func_00279E00();
                }
            }
            return 0;
        }
    }
    while (0);
    return 1;
}
