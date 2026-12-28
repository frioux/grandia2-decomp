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
extern s32 D_00401818;
extern s32 D_0040182C;
extern s32 D_0040183C;
extern s32 D_00401840;
extern u8 movVoBuf[];
extern u8 movVideoDec[];
extern u8 D_003F3750[];
extern u8 threadGp[];
extern u8 D_00DBD5C0[];
extern u8 D_00ED55C0[];
extern u8 D_00ED7640[];
extern u8 D_00ED7E80[];
extern u8 D_00F75E80[];
extern u8 D_010F5EC0[];
extern u8 D_010F82C0[];
extern u8 D_011382C0[];
extern u8 D_0113BEC0[];
extern u8 D_0113C6C0[];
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
    u8 *buf = D_00F75E80;
    u8 *vd = movVideoDec;
    s32 prio = 2;
    void *gp = threadGp;
    D_00401818 = 0;
    D_0040182C = 1;
    *((volatile u32 *) 0x1000E000) |= 3;
    *((volatile u32 *) 0x1000E010) = 4;
    readBufCreate(buf);
    sceMpegInit(prio);
    videoDecCreate(vd, D_00ED7E80, 0x9E000, D_010F82C0, D_00ED7640, 0x80, D_011382C0, 0x280);
    audioDecCreate(D_003F3750, D_010F5EC0, 0x2400, 0x1000);
    videoDecSetStream(vd, 0, 0, videoCallback, buf);
    voBufCreate(movVoBuf, (((u32) D_00DBD5C0) & 0x0FFFFFFF) | 0x20000000, D_00ED55C0, 2);
    tp.entry = defMain;
    tp.stack = D_0113BEC0;
    tp.stackSize = 0x800;
    tp.initPriority = prio;
    tp.gpReg = gp;
    tp.option = 0;
    D_00401840 = CreateThread(&tp);
    StartThread(D_00401840, 0);
    tp.entry = videoDecMain;
    tp.stack = D_0113C6C0;
    tp.stackSize = 0x4000;
    tp.initPriority = prio;
    tp.gpReg = gp;
    tp.option = 0;
    D_0040183C = CreateThread(&tp);
    StartThread(D_0040183C, vd);
}
