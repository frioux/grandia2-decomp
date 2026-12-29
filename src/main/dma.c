/* DMA channels. */
#include "common.h"

typedef struct {
    u8 bytes[0x14];
} Unk261098;

extern s32 sceDmaGetChan();
extern s32 dmaChannels[];
extern volatile u32 *dmaChcrRegs[];
extern void sceDmaSend(s32);
extern s32 func_0027CCD0(s32);
extern s32 func_0027CCF0(s32);
extern Unk261098 dmaEnvs[];
extern void sceDmaGetEnv(Unk261098 *);
extern s32 sceDmaPutEnv(void *);
extern void sceDmaReset(s32);
extern void vifAddFlusha();
extern void vifDirectBegin();
extern void vifDirectAddQwords(s32, s32);
extern void vifDirectEnd();
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;

void dmaOpenChannel(s32 arg0) {
    *((s32 *) ((arg0 * 4) + ((u8 *) (dmaChannels)))) = sceDmaGetChan();
}

s32 dmaSync(s32 channel, s32 wait) {
    s32 i;

    if (wait != 0) {
        volatile u32 *reg = dmaChcrRegs[channel];

        if (*reg & 0x100) {
            do {
                for (i = 0x31; i >= 0; i--) {
                }
            } while (*reg & 0x100);
        }
    } else {
        return *dmaChcrRegs[channel] & 0x100;
    }
    return 0;
}

void dmaSend(s32 channel) {
    sceDmaSend(dmaChannels[channel]);
}

s32 func_00261038(s32 arg0) {
    return func_0027CCD0(*((s32 *) ((arg0 * 4) + ((u8 *) (dmaChannels)))));
}

s32 func_00261068(s32 arg0) {
    return func_0027CCF0(*((s32 *) ((arg0 * 4) + ((u8 *) (dmaChannels)))));
}

void dmaGetEnv(s32 index) {
    sceDmaGetEnv(&dmaEnvs[index]);
}

s32 dmaPutEnv(s32 arg0) {
    return sceDmaPutEnv((s32 *) ((arg0 * 0x14) + ((u8 *) (&dmaEnvs))));
}

void dmaReset(void) {
    sceDmaReset(1);
}

void vifDirectSend(s32 arg0, s32 arg1) {
    vifAddFlusha();
    vifDirectBegin();
    vifDirectAddQwords(arg0, arg1);
    vifDirectEnd();
}

void njSetBlendFromAttr(u16 format) {
    switch (format & 0x3800) {
    case 0x0:
        njBlendSrcMode = 11;
        break;
    case 0x800:
        njBlendSrcMode = 10;
        break;
    case 0x1000:
        njBlendSrcMode = 3;
        break;
    case 0x1800:
        njBlendSrcMode = 5;
        break;
    case 0x2000:
        njBlendSrcMode = 8;
        break;
    case 0x2800:
        njBlendSrcMode = 6;
        break;
    case 0x3000:
        njBlendSrcMode = 2;
        break;
    case 0x3800:
        njBlendSrcMode = 4;
        break;
    }
    switch (format & 0x700) {
    case 0x0:
        njBlendDstMode = 11;
        break;
    case 0x100:
        njBlendDstMode = 10;
        break;
    case 0x200:
        njBlendDstMode = 9;
        break;
    case 0x300:
        njBlendDstMode = 7;
        break;
    case 0x400:
        njBlendDstMode = 8;
        break;
    case 0x500:
        njBlendDstMode = 6;
        break;
    case 0x600:
        njBlendDstMode = 2;
        break;
    case 0x700:
        njBlendDstMode = 4;
        break;
    }
}
