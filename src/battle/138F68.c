#include "common.h"

/* A timed effect: what it is doing and for how many frames. */
typedef struct {
    s32 state;
    s32 timer;
    void *data;
} Unk1702E0;

typedef struct {
    s32 state;
    s32 timer;
    u8 unk8[0x28];
} Unk16F950;

extern Unk16F950 D_0016F950[32];
extern Unk1702E0 *D_001702E0[12];
extern Unk1702E0 *D_00170310[12];

void func_00138F68(void) {
    Unk16F950 *e = D_0016F950;
    s32 i;

    for (i = 31; i >= 0; i--, e++) {
        if (e->state != 0 && e->timer < 0) {
            e->timer = 0;
        }
    }
    for (i = 0; i < 12; i++) {
        if (D_001702E0[i] != 0 && D_001702E0[i]->timer < 0) {
            D_001702E0[i]->timer = 0;
        }
        if (D_00170310[i] != 0 && D_00170310[i]->timer < 0) {
            D_00170310[i]->timer = 0;
        }
    }
}
