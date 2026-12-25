#include "common.h"

typedef struct {
    s32 state;
    s32 timer;
    s32 mask;
} Unk1702E0;

extern Unk1702E0 *D_00170310[12];
extern s32 D_00165648;
extern void func_0010F570(void *block);

void func_00138428(void) {
    s32 i;
    Unk1702E0 *p;

    for (i = 0; i < 12; i++) {
        p = D_00170310[i];
        if (p != 0) {
            if (p->timer < 0) {
                if (D_00165648 != 12) {
                    continue;
                }
                p->timer = 0;
            }
            if (p->state < 4) {
                if (++p->timer >= 0x20) {
                    p->timer = 0;
                    p->state++;
                }
                if (p->state < 4 && !((p->mask >> p->state) & 1)) {
                    do {
                        p->state++;
                        p->timer = 0;
                    } while (p->state < 4 && !((p->mask >> p->state) & 1));
                }
            } else {
                func_0010F570(D_00170310[i]);
                D_00170310[i] = 0;
            }
        }
    }
}
