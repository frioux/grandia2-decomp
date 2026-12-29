/* The movie player: its interface, set-up and the loop that reads the stream. */
/* G: 8 */
#include "common.h"
#include "fs.h"

typedef struct {
    u8 unk0[0x8];
} Info;

typedef struct {
    u8 unk0[0x8];
    s32 frames;
} VideoDec;

typedef struct {
    u8 data[0x180008];
    s32 size;
} Ring;

typedef struct {
    u8 unk0[0x2C];
    s32 count;
} Display;

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
} ThreadParam;

extern IopStatus *sndIopStatus;
extern void voBufDecCount(s32 *);
extern u8 movVoBuf[];
extern volatile s32 movFrameSent;
extern volatile s32 movDispActive;
extern volatile s32 movVblankCount;
extern volatile s32 movFrameStarve;
extern u8 movVideoDec[];
extern s32 movAbortRequest;
extern s32 movHalfWidth;
extern s32 movHalfHeight;
extern f32 movPosX;
extern f32 movPosY;
extern s32 movDispDirty;
extern f32 movWidth;
extern f32 movHeight;
extern f32 movDepth;
extern s32 movVisible;
extern s32 movPauseRequest;
extern s32 movWithSound;
extern s32 movTextureBase;
extern s32 movPlayStep;
extern s32 movFrameCount;
extern s32 movReadLeft;
extern s32 movRemain;
extern s32 movStarted;
extern s32 D_00401A10;
extern s32 D_00401A14;
extern s32 D_00401A18;
extern s32 movResult;
extern s32 movStallCount;
extern s32 movReadState;
extern s32 movReadSectors;
extern s32 movDataSize;
extern s32 D_00401A30;
extern char movFileName[];
extern char *strcpy(char *, const char *);
extern s32 movFileSize;
extern Info movFileInfo;
extern s32 movAudioStream;
extern s32 movDataStream;
extern s8 sndMovieStreaming;
extern s32 movAudioHeld;
extern u8 movReadBuf[];
extern s32 fsDiscStatus(s32);
extern s32 fsFind();
extern s32 fsOpen(char *);
extern s32 fsClose(s32);
extern s32 fsRead(s32, s32);
extern s32 iopCommand(s16, s32, s32, s32);
extern s32 movInitialized;
extern u8 movAudioDec[];
extern s32 sceGsSyncPath(s32, s32);
extern s32 iopUpdate();
extern s32 iopBusyWait(void);
extern void FlushCache(s32);
extern void audioDecReset(u8 *);
extern s32 sdPause(s32);
extern s32 movPaused;
extern u8 D_0007FFFF[];
s32 videoDecGetState(VideoDec *);
s32 videoDecAbort(u8 *);
s32 readBufBeginPut(Ring *, u8 **);
s32 readBufEndPut(Ring *, s32);
s32 readBufBeginGet(Ring *, u8 **);
s32 readBufEndGet(Ring *, s32);
s32 fsAvailable(s32, s32);
s32 fsStartTransfer(s32, u8 *, s32);
s32 fsPumpTransfer(s32);
s32 sceMpegDemuxPssRing(VideoDec *, u8 *, s32, Ring *, s32);
s32 voBufIsFull(u8 *);
s32 audioDecStart(u8 *);
s32 videoDecFlush(VideoDec *);
s32 videoDecIsFlushed(VideoDec *);
extern void RotateThreadReadyQueue(s32);
extern s32 movDecThreadId;
extern s32 movDefThreadId;
extern u8 movVoBufData[];
extern u8 movVoBufTag[];
extern u8 movViBufTag[];
extern u8 movMpegWork[];
extern u8 movAudioBuf[];
extern u8 movViBufData[];
extern u8 movTimeStamps[];
extern u8 movDefStack[];
extern u8 movDecStack[];
extern s32 readBufCreate(u8 *);
extern s32 sceMpegInit(void);
extern s32 videoDecCreate(u8 *, u8 *, s32, u8 *, u8 *, s32, u8 *, s32);
extern s32 audioDecCreate(u8 *, u8 *, s32, s32);
extern s32 videoDecSetStream(u8 *, s32, s32, void (*)(void), u8 *);
extern s32 voBufCreate(u8 *, u32, u8 *, s32);
extern s32 CreateThread(ThreadParam *);
extern s32 StartThread(s32, void *);
extern void videoCallback(void);
extern void videoDecMain(void);
extern void readBufDelete(void *), voBufDelete(void *), videoDecDelete(void *), audioDecDelete(void *);
extern void TerminateThread(s32), DeleteThread(s32);

void movInit(void);
s32 movReadLoop(VideoDec *vd, Ring *ring);
void movTerm(void);
void switchThread(void);
void defMain(void);

s32 movReleaseFrame(void) {
    if (movFrameSent != 0) {
        voBufDecCount(&movVoBuf[0]);
        movFrameSent = 0;
    }
    return 0;
}

s32 movIsFrameSent(void) {
    return movFrameSent;
}

/* matching quirk: movReadLoop was built expecting a result, which there is none of */
s32 movDispStart(s32 unused) {
    movDispActive = 1;
    movVblankCount = 0;
    movFrameStarve = 0;
}

s32 movDispEnd(void) {
    movDispActive = 0;
    movFrameSent = 0;
    movFrameStarve = 0;
}

void movGetSize(s32 *arg0, s32 *arg1) {
    *arg0 = *(s32 *)(movVideoDec + 0);
    *arg1 = *(s32 *)(movVideoDec + 4);
}

void movRequestAbort(void) {
    movAbortRequest = 1;
}

void movSetScreenSize(s32 arg0, s32 arg1) {
    movHalfWidth = arg0 >> 1;
    movHalfHeight = arg1 >> 1;
}

void movPlayerSetPosition(f32 fparg0, f32 fparg1) {
    movPosX = fparg0;
    movPosY = fparg1;
    movDispDirty = 1;
}

void movPlayerSetSize(f32 fparg0, f32 fparg1) {
    movWidth = fparg0;
    movHeight = fparg1;
    movDispDirty = 1;
}

void movPlayerSetDepth(f32 fparg0) {
    movDepth = fparg0;
    movDispDirty = 1;
}

void movPlayerSetVisible(s32 arg0) {
    movVisible = arg0;
}

void movSetPause(s32 arg0) {
    movPauseRequest = arg0 + 1;
}

s32 movPlay(const char *name, s32 a, s32 b) {
    movWithSound = a;
    movTextureBase = b;
    movPlayStep = 1;
    movDataSize = 0;
    movStarted = 0;
    D_00401A10 = 0;
    D_00401A14 = 0;
    D_00401A18 = 0;
    movFrameCount = 0;
    movDispDirty = 0;
    movResult = 0;
    movStallCount = 0;
    movReadState = 0;
    movReadSectors = 0;
    D_00401A30 = 0;
    movRemain = 0;
    movReadLeft = 0;
    strcpy(movFileName, name);
    return 0;
}

void movPlayerGetTime(s32 *arg0, s32 *arg1) {
    *arg0 = movFrameCount;
    *arg1 = 0x1E;
}

s32 movPlayerUpdate(void) {
    s32 size;

    switch (movPlayStep) {
    case 0:
        return 0;
    case 1:
        movPlayStep++;
        return 2;
    case 2:
        if (fsDiscStatus(0) & 0x21) {
            return 0;
        }
        movFileSize = fsFind(movFileName, &movFileInfo);
        if (movFileSize < 0) {
            return 0;
        }
        movAudioStream = fsOpen(movFileName);
        if (movAudioStream < 0) {
            return 0;
        }
        movDataStream = fsOpen(movFileName);
        if (movDataStream < 0) {
            fsClose(movAudioStream);
            return 0;
        }
        movPlayStep++;
        return 2;
    case 3:
        if (movWithSound != 0) {
            if (sndIopStatus->files[3].state != 0) {
                movWithSound = -0x40;
            }
            if (sndIopStatus->files[3].ready > 0) {
                movWithSound = -0x41;
            }
            if (movWithSound < 0) {
                fsClose(movAudioStream);
                fsClose(movDataStream);
                return 0;
            }
        }
        movPlayStep++;
        return 2;
    case 4:
        if (movWithSound != 0 && iopCommand(0x208, 1, 0, 0) == 0) {
            return 2;
        }
        movPlayStep++;
        return 2;
    case 5:
        if (fsRead(movAudioStream, movFileSize >> 11) < 0) {
            fsClose(movAudioStream);
            fsClose(movDataStream);
            return 0;
        }
        sndMovieStreaming = -1;
        if (movWithSound != 0) {
            iopCommand(0x300, movAudioStream, movDataStream, 3);
        } else {
            iopCommand(0x301, movAudioStream, movDataStream, 3);
        }
        movPlayStep++;
        return 2;
    case 6:
        if (sndIopStatus->movieState < 2) {
            return 2;
        }

            size = sndIopStatus->files[movDataStream].unk1C;
            movPlayStep++;
            movDataSize = size;
            movAbortRequest = 0;
            movAudioHeld = 0;
            movReadLeft = size;
            movRemain = size;
            movInit();
        return 2;
    default:
        return movReadLoop(movVideoDec, movReadBuf);
    }
}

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
                if (((movReadState == 0) && (sndIopStatus->movieState >= 3)) && (getsize > 0x60000)) {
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

void switchThread(void) {
    RotateThreadReadyQueue(2);
}

void movInit(void) {
    ThreadParam tp;
    s32 priority;
    void *gp;

    movFrameStarve = 0;
    movInitialized = 1;
    *(volatile u32 *) 0x1000E000 |= 3;
    *(volatile u32 *) 0x1000E010 = 4;
    priority = 2;
    /* the compiler's own load of the address is placed elsewhere */
    __asm__("la %0, threadGp" : "=r"(gp));
    readBufCreate(movReadBuf);
    sceMpegInit();
    videoDecCreate(movVideoDec, movMpegWork, 0x9E000, movViBufData, movViBufTag, 0x80, movTimeStamps, 0x280);
    audioDecCreate(movAudioDec, movAudioBuf, 0x2400, 0x1000);
    videoDecSetStream(movVideoDec, 0, 0, videoCallback, movReadBuf);
    voBufCreate(movVoBuf, ((u32) movVoBufData & 0x0FFFFFFF) | 0x20000000, movVoBufTag, 2);
    tp.entry = defMain;
    tp.stack = movDefStack;
    tp.stackSize = 0x800;
    tp.initPriority = priority;
    tp.gpReg = gp;
    tp.option = 0;
    movDefThreadId = CreateThread(&tp);
    StartThread(movDefThreadId, 0);
    tp.entry = videoDecMain;
    tp.stack = movDecStack;
    tp.stackSize = 0x4000;
    tp.initPriority = priority;
    tp.gpReg = gp;
    tp.option = 0;
    movDecThreadId = CreateThread(&tp);
    StartThread(movDecThreadId, movVideoDec);
}

void movTerm(void) {
    readBufDelete(movReadBuf);
    voBufDelete(movVoBuf);
    TerminateThread(movDecThreadId);
    DeleteThread(movDecThreadId);
    TerminateThread(movDefThreadId);
    DeleteThread(movDefThreadId);
    videoDecDelete(movVideoDec);
    audioDecDelete(movAudioDec);
}

void defMain(void) {
loop_1:
    switchThread();
    goto loop_1;
}
