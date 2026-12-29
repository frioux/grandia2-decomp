#include "common.h"

extern s32 dmaChannels[];
extern void sceDmaSend(s32);
extern s32 func_0027CCD0(s32);
extern s32 func_0027CCF0(s32);

void dmaSend(s32 channel) {
    sceDmaSend(dmaChannels[channel]);
}

s32 func_00261038(s32 arg0) {
    return func_0027CCD0(*((s32 *) ((arg0 * 4) + ((u8 *) (&dmaChannels)))));
}

s32 func_00261068(s32 arg0) {
    return func_0027CCF0(*((s32 *) ((arg0 * 4) + ((u8 *) (&dmaChannels)))));
}
