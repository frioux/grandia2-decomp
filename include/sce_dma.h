/* Sony's libdma structures. */
#ifndef SCE_DMA_H
#define SCE_DMA_H

#include "common.h"

/* A channel's control register. */
typedef struct tD_CHCR {
    u32 DIR : 1;
    u32 p0 : 1;
    u32 MOD : 2;
    u32 ASP : 2;
    u32 TTE : 1;
    u32 TIE : 1;
    u32 STR : 1;
    u32 p1 : 7;
    u32 TAG : 16;
} tD_CHCR;

/* A channel's registers. */
typedef struct sceDmaChan {
    volatile tD_CHCR chcr;
    u32 p0[3];
    void *madr;
    u32 p1[3];
    u32 qwc;
    u32 p2[3];
    void *tadr;
    u32 p3[3];
    void *asr0;
    u32 p4[3];
    void *asr1;
    u32 p5[3];
    u32 p6[8];
    void *sadr;
    u32 p7[3];
} sceDmaChan;

/* The controller's settings that are not a channel's. */
typedef struct sceDmaEnv {
    u8 sts;
    u8 std;
    u8 mfd;
    u8 rcycle;
    u16 express;
    u16 notify;
    u16 sqwc;
    u16 tqwc;
    void *rbadr;
    u32 rbmsk;
} sceDmaEnv;

#endif
