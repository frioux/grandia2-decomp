/* Parked: score 585. */
#include "common.h"
/* G: 8 */

typedef struct  {
    s32 id;
    u8 pad4[0x40];
} Unk1020BC;
extern s32 D_00165D48;

Unk1020BC *EffectTableFind(s32 id) {
    s32 n = *(*((s32 **) 0x1020C0));
    Unk1020BC *p = *((Unk1020BC **) 0x1020BC);
    for (; n > 0; n--, p++) {
        if (p->id == id) {
            return p;
        }
    }
    D_00165D48++;
    p = *((Unk1020BC **) 0x1020BC);
    for (n = *(*((s32 **) 0x1020C0)); n > 0; n--, p++) {
        if (p->id == 0x1000) {
            return p;
        }
    }
    return *((Unk1020BC **) 0x1020BC);
}
