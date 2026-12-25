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

/* Runs the live effects and then the particles.
 * Parked: the first loop steps its pointer and counter at other places. */
void func_0012C918(void) {
    s32 i;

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
    for (i = 0; i < 128; i++) {
        if (!(D_0016D958[i].time <= 0.0f) && D_0016D958[i].kind > 0) {
            switch (D_0016D958[i].kind) {
            case 1:
                func_0012CC70(&D_0016D958[i]);
                break;
            case 2:
                func_0012CCA0(&D_0016D958[i]);
                break;
            }
        }
    }
}
