#include "common.h"

typedef struct {
    f32 time;
    s32 unk4;
    s32 kind;
    u8 unkC[0x14];
} Particle;

typedef struct {
    s32 kind;
} Effect;

extern Effect *ptclBtlDustGroups[32];
extern Particle ptclBtlDustPool[128];
extern void PtclBtlDustPuffUpdate(Particle *p);
extern void PtclBtlDustCloudUpdate(Particle *p);
extern void PtclBtlDustRingUpdate(s32 i);
extern void PtclBtlDustSprayUpdate(s32 i);

/* Runs the live effects and then the particles. */
void PtclBtlDustUpdate(void) {
    s32 i;
    s32 j;
    Effect **pp;
    Particle *p;

    for (i = 0; i < 32; i++) {
        if (ptclBtlDustGroups[i] != 0) {
            switch (ptclBtlDustGroups[i]->kind) {
            case 0x80:
                PtclBtlDustRingUpdate(i);
                break;
            case 0x81:
                PtclBtlDustSprayUpdate(i);
                break;
            }
        }
    }
    p = ptclBtlDustPool;
    for (j = 0; j < 128; j++) {
        if (!(p->time <= 0.0f) && p->kind > 0) {
            switch (p->kind) {
            case 1:
                PtclBtlDustPuffUpdate(p);
                break;
            case 2:
                PtclBtlDustCloudUpdate(p);
                break;
            }
        }
        p++;
    }
}
