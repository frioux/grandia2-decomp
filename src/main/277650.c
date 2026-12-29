#include "common.h"
/* G: 8 */

extern s32 movResult;
extern s32 movReadLeft;
extern s32 movWithSound;
extern s32 movAudioHeld;
extern s32 movInitialized;
extern s32 movAudioStream;
extern s32 movDataStream;
extern s8 sndMovieStreaming;
extern u8 movAudioDec[];
extern void movTerm(void);
extern s32 sceGsSyncPath(s32, s32);
extern s32 iopUpdate();
extern s32 iopBusyWait(void);
extern void FlushCache(s32);
extern s32 iopCommand(s16, s32, s32, s32);
extern s32 fsClose(s32);
extern void audioDecReset(u8 *);
extern s32 fsDiscStatus(s32);
extern s32 sdPause(s32);

s32 movStop(void) {
    s32 i;

    if (movResult != -1) {
        if (movInitialized != 0) {
            movTerm();
        }
        while (sceGsSyncPath(1, 0) != 0) {
        }
        iopUpdate();
        iopBusyWait();
        FlushCache(0);
        iopCommand(0x310, 0, 0, 3);
        fsClose(movAudioStream);
        fsClose(movDataStream);
        if (movWithSound != 0) {
            audioDecReset(movAudioDec);
        }
        do {
            while (sceGsSyncPath(1, 0) != 0) {
            }
            iopUpdate();
            iopBusyWait();
        } while ((fsDiscStatus(0) & 0x21) != 0);
        if (movAudioHeld != 0) {
            if (movWithSound != 0) {
                sdPause(0);
            }
            movAudioHeld = 0;
        }
        sndMovieStreaming = 0;
        while (sceGsSyncPath(1, 0) != 0) {
        }
        if (movReadLeft > 0) {
            for (i = 599; i >= 0; i--) {
                iopUpdate();
                iopBusyWait();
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
extern s32 movRemain;
extern s32 movStarted;
extern s32 movStallCount;
extern s32 movReadState;
extern s32 movReadSectors;
extern volatile s32 movFrameStarve;
extern s32 movPaused;
extern s32 movPauseRequest;
extern s32 movAbortRequest;
extern Display *sndIopStatus;
extern u8 movVoBuf[];
extern u8 D_0007FFFF[];
extern u8 movVideoDec[];

s32 videoDecGetState(VideoDec *);
s32 videoDecAbort(u8 *);
s32 movIsFrameSent();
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
s32 movDispStart(s32);
s32 audioDecStart(u8 *);
s32 videoDecFlush(VideoDec *);
s32 videoDecIsFlushed(VideoDec *);
s32 movDispEnd(void);

s32 movReadLoop(VideoDec *vd, Ring *ring) {
    u8 *put;
    u8 *get;
    s32 getsize;
    s32 n;
    if ((movRemain >= 5) && (videoDecGetState(vd) != 3)) {
        if (movAbortRequest != 0) {
            videoDecAbort(movVideoDec);
            movResult = 1;
            return 1;
        }
        if (((movPauseRequest != 0) && (vd->frames >= 2)) && (movIsFrameSent() == 0)) {
            if (movPauseRequest == 1) {
                if (movPaused != 0) {
                    if (movWithSound != 0) {
                        sdPause(0);
                    }
                    movPaused = 0;
                }
            } else
                if (movPaused == 0) {
                if (movWithSound != 0) {
                    sdPause(1);
                }
                movPaused = 1;
            }
            movPauseRequest = 0;
        }
        getsize = readBufBeginPut(ring, &put);
        fsDiscStatus(0);
        if ((movReadLeft > 0) && (getsize > 0x20000)) {
            switch (movReadState) {
                case 0:
                    n = fsAvailable(movDataStream, 0);
                    if (n < 0) {
                    movResult = -0x11;
                    break;
                }
                    if (n >= 0x40) {
                    movReadSectors = 0x40;
                    movResult = fsStartTransfer(movDataStream, put, 0x40);
                    if (movResult == 0) {
                        movReadState = 1;
                    }
                } else
                    if ((movReadLeft <= 0x1FFFF) && ((n << 11) < getsize)) {
                    movResult = fsStartTransfer(movDataStream, put, n);
                    if (movResult == 0) {
                        movReadState = 1;
                    }
                }
                    break;
                case 1:
                    if (fsPumpTransfer(movDataStream) == 0) {
                    n = movReadSectors << 11;
                    readBufEndPut(ring, n);
                    movReadState = 0;
                    movReadLeft -= n;
                }
                    break;
            }
        }
        switchThread();
        getsize = readBufBeginGet(ring, &get);
        if ((getsize > 0) && (movReadState == 0)) {
            n = sceMpegDemuxPssRing(vd, get, getsize, ring, ring->size);
            if (n == 0) {
                if ((++movStallCount) > 0x27100) {
                    videoDecAbort(movVideoDec);
                    for (n = 0x80000; n != 0; n--) {
                    }
                    movResult = -3;
                    return 0;
                }
                if (((movFrameStarve >= 2) && (movAudioHeld == 0)) && ((movWithSound == 0) || (sdPause(1) >= 0))) {
                    movAudioHeld = 1;
                }
            } else {
                if (((movAudioHeld != 0) && (movFrameStarve == 0)) && ((movWithSound == 0) || (sdPause(0) >= 0))) {
                    movAudioHeld = 0;
                }
                movStallCount = 0;
            }
            readBufEndGet(ring, n);
            movRemain -= n;
        } else
            if (getsize == 0) {
            if ((++movStallCount) > 0x186A0) {
                videoDecAbort(movVideoDec);
                for (n = 0x80000; n != 0; n--) {
                }
                movResult = -4;
                return 0;
            }
            if (((movFrameStarve >= 2) && (movAudioHeld == 0)) && ((movWithSound == 0) || (sdPause(1) >= 0))) {
                movAudioHeld = 1;
            }
        }
        if (movStarted == 0) {
            if (voBufIsFull(movVoBuf) != 0) {
                if (((movReadState == 0) && (sndIopStatus->count >= 3)) && (getsize > 0x60000)) {
                    movDispStart(1);
                    if (movWithSound != 0) {
                        audioDecStart(movAudioDec);
                    }
                    iopBusyWait();
                    movStarted = 1;
                }
            }
        }
        return 1;
    }
    if ((movReadLeft == 0) && (movRemain == 0)) {
        movResult = -1;
        return 0;
    }
    do {
        if (movRemain < 0x801) {
            do {
            }
            while (0);
            movResult = 0;
            if (videoDecFlush(vd) == 0) {
                yield:
                switchThread();
                return 1;
            }
            if (((movResult != (-2)) && (videoDecIsFlushed(vd) == 0)) && (videoDecGetState(vd) != 3)) {
                goto yield;
            }
            movDispEnd();
            if (movReadState != 0) {
                while (fsPumpTransfer(movDataStream) == 0) {
                    while (sceGsSyncPath(1, 0) != 0) {
                    }
                    iopUpdate();
                    iopBusyWait();
                }
            }
            return 0;
        }
    }
    while (0);
    return 1;
}
