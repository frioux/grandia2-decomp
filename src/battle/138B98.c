#include "common.h"

/* A timed effect: what it is doing and for how many frames. */
typedef struct {
    s32 state;
    s32 timer;
    void *data;
} Unk1702E0;

typedef struct {
    s32 flags;
    u8 unk4[0x250];
} Unk161B78;

extern Unk161B78 D_00161B78[12];
extern Unk1702E0 *D_00170370[12];
extern void func_0010F570(void *block);

void func_00138B98(void) {
    s32 i;
    Unk1702E0 *p;

    for (i = 0; i < 12; i++) {
        p = D_00170370[i];
        if (p != 0) {
            switch (p->state) {
            case 0:
                if (p->timer == 2) {
                    if (D_00161B78[i].flags & 1) {
                        func_0010F570(p);
                        D_00170370[i] = 0;
                        continue;
                    }
                } else if (p->timer >= 0x18) {
                    p->state = 1;
                    p->timer = 0;
                }
                break;
            case 1:
                if (p->timer >= 0x14) {
                    p->state = 2;
                    p->timer = 0;
                }
                break;
            case 2:
                if (p->timer >= 0x40) {
                    func_0010F570(p);
                    D_00170370[i] = 0;
                    continue;
                }
                break;
            }
            p->timer++;
        }
    }
}
