/* score 395: the frame and the constants match; the registers of the hoisted
 * addresses differ (the argument to sceMpegInit is a search construct). */
#include "common.h"
/* G: 8 */

struct ThreadParam {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
};
extern s32 movFrameStarve;
extern s32 movInitialized;
extern s32 movDecThreadId;
extern s32 movDefThreadId;
extern u8 movVoBuf[];
extern u8 movVideoDec[];
extern u8 movAudioDec[];
extern u8 threadGp[];
extern u8 movVoBufData[];
extern u8 movVoBufTag[];
extern u8 movViBufTag[];
extern u8 movMpegWork[];
extern u8 movReadBuf[];
extern u8 movAudioBuf[];
extern u8 movViBufData[];
extern u8 movTimeStamps[];
extern u8 movDefStack[];
extern u8 movDecStack[];
extern s32 readBufCreate(u8 *);
extern s32 sceMpegInit();
extern s32 videoDecCreate(u8 *, u8 *, s32, u8 *, u8 *, s32, u8 *, s32);
extern s32 audioDecCreate(u8 *, u8 *, s32, s32);
extern s32 videoDecSetStream(u8 *, s32, s32, void (*)(void), u8 *);
extern s32 voBufCreate(u8 *, u32, u8 *, s32);
extern s32 CreateThread(struct ThreadParam *);
extern s32 StartThread(s32, void *);
extern void videoCallback(void);
extern void defMain(void);
extern void videoDecMain(void);

void movInit(void) {
    struct ThreadParam tp;
    u8 *buf = movReadBuf;
    u8 *vd = movVideoDec;
    s32 prio = 2;
    void *gp = threadGp;
    movFrameStarve = 0;
    movInitialized = 1;
    *((volatile u32 *) 0x1000E000) |= 3;
    *((volatile u32 *) 0x1000E010) = 4;
    readBufCreate(buf);
    sceMpegInit(prio);
    videoDecCreate(vd, movMpegWork, 0x9E000, movViBufData, movViBufTag, 0x80, movTimeStamps, 0x280);
    audioDecCreate(movAudioDec, movAudioBuf, 0x2400, 0x1000);
    videoDecSetStream(vd, 0, 0, videoCallback, buf);
    voBufCreate(movVoBuf, (((u32) movVoBufData) & 0x0FFFFFFF) | 0x20000000, movVoBufTag, 2);
    tp.entry = defMain;
    tp.stack = movDefStack;
    tp.stackSize = 0x800;
    tp.initPriority = prio;
    tp.gpReg = gp;
    tp.option = 0;
    movDefThreadId = CreateThread(&tp);
    StartThread(movDefThreadId, 0);
    tp.entry = videoDecMain;
    tp.stack = movDecStack;
    tp.stackSize = 0x4000;
    tp.initPriority = prio;
    tp.gpReg = gp;
    tp.option = 0;
    movDecThreadId = CreateThread(&tp);
    StartThread(movDecThreadId, vd);
}
