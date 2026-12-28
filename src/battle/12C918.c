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

extern Effect *D_0016E958[32];
extern Particle D_0016D958[128];
extern void func_0012CC70(Particle *p);
extern void func_0012CCA0(Particle *p);
extern void func_0012CD08(s32 i);
extern void func_0012CE48(s32 i);

/* Runs the live effects and then the particles. */
void func_0012C918(void) {
    s32 i;
    s32 j;
    Effect **pp;
    Particle *p;

    for (i = 0; i < 32; i++) {
        if (D_0016E958[i] != 0) {
            switch (D_0016E958[i]->kind) {
            case 0x80:
                func_0012CD08(i);
                break;
            case 0x81:
                func_0012CE48(i);
                break;
            }
        }
    }
    p = D_0016D958;
    for (j = 0; j < 128; j++) {
        if (!(p->time <= 0.0f) && p->kind > 0) {
            switch (p->kind) {
            case 1:
                func_0012CC70(p);
                break;
            case 2:
                func_0012CCA0(p);
                break;
            }
        }
        p++;
    }
}
