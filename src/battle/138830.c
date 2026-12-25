#include "common.h"

/* A timed effect: what it is doing and for how many frames. */
typedef struct {
    s32 state;
    s32 timer;
    void *data;
} Unk1702E0;

extern Unk1702E0 *D_00170340[12];
extern void func_0010F570(void *block);

void func_00138830(void) {
    s32 i;
    Unk1702E0 *p;

    for (i = 0; i < 12; i++) {
        p = D_00170340[i];
        if (p != 0) {
            switch (p->state) {
            case 0:
                if (p->timer >= 0x10) {
                    p->timer = 0;
                    p->state = 1;
                }
                break;
            case 1:
                if (p->timer >= 0x40) {
                    func_0010F570(p);
                    D_00170340[i] = 0;
                    continue;
                }
                break;
            }
            p->timer++;
        }
    }
}
