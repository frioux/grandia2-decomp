/* score 1015: the disc puts the shift of the second unsigned conversion elsewhere. */
#include "common.h"
#pragma cc 991111-01

extern u8 D_0040FF70[];
extern s32 syMallocFreeSize;
extern u32 gsSwapTimerCount;
extern u32 vifDmaTimerCount;
extern s32 D_002E7090;
extern s32 gsFrameCount;
extern s32 D_002E70DC;
extern s32 thTexManCount;
extern s32 thTexBufferCount;
extern char D_003FD560[];
extern char D_003FD590[];
extern char D_003FD5B0[];
extern char D_003FD5B8[];
extern char D_003FD5D8[];
extern s32 dbgUiUpdate(void *, s32);
extern void printf(const char *, ...);
extern void vifAddFlusha(void);
extern void vifDirectBegin(void);
extern void vifDirectAddQwords(void *, s32);
extern void vifDirectEnd(void);
extern s32 gsMemGetFree(void);
extern void njPrint(s32, const char *, ...);
extern void njPrintFlush(void);

/* Send the debug text overlay, with the frame's timing figures. */
void videoPktPost(void) {
    s32 size = dbgUiUpdate(D_0040FF70, 0);
    f32 cpu;
    f32 gpu;

    if (size > 0x1000) {
        printf(D_003FD560);
    }
    vifAddFlusha();
    vifDirectBegin();
    vifDirectAddQwords(D_0040FF70, size);
    vifDirectEnd();
//{
    cpu = gsSwapTimerCount * 100.0f / 9765.625f;
    gpu = vifDmaTimerCount * 100.0f / 9765.625f;
//|
    cpu = (f32)gsSwapTimerCount * 100.0f / 9765.625f;
    gpu = (f32)vifDmaTimerCount * 100.0f / 9765.625f;
//|
    {
        f32 a = gsSwapTimerCount;

        cpu = a * 100.0f / 9765.625f;
    }
    {
        f32 b = vifDmaTimerCount;

        gpu = b * 100.0f / 9765.625f;
    }
//|
    {
        s32 a = gsSwapTimerCount;
        u32 b;

        cpu = a * 100.0f / 9765.625f;
        gpu = b * 100.0f / 9765.625f;
        b = vifDmaTimerCount;
    }
//|
    cpu = 100.0f * gsSwapTimerCount / 9765.625f;
    gpu = 100.0f * vifDmaTimerCount / 9765.625f;
//}
    if (D_002E7090 != 0) {
        njPrint(0x240002, D_003FD590, gsFrameCount, syMallocFreeSize / 1024, gsMemGetFree());
        njPrint(0x480002, D_003FD5B0, thTexManCount);
        njPrint(0x240003, D_003FD5B8, cpu, gpu, (0x80000 - D_002E70DC) / 256);
        njPrint(0x470003, D_003FD5D8, thTexBufferCount);
    }
    njPrintFlush();
}
