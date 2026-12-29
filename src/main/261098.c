#include "common.h"

typedef struct {
    u8 bytes[0x14];
} Unk261098;

extern Unk261098 dmaEnvs[];
extern void sceDmaGetEnv(Unk261098 *);
extern s32 sceDmaPutEnv(void *);

void dmaGetEnv(s32 index) {
    sceDmaGetEnv(&dmaEnvs[index]);
}

s32 dmaPutEnv(s32 arg0) {
    return sceDmaPutEnv((s32 *) ((arg0 * 0x14) + ((u8 *) (&dmaEnvs))));
}
