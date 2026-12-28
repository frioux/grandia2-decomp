/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 190 */
#include "common.h"

/* volatile in delay slots */

struct sceDmaEnv;
void func_0027C218(u8 *, s32);
s32 sceDmaPutEnv(struct sceDmaEnv *);
s32 func_0027C278(s32);
typedef struct  {
    u32 chcr;
    u32 pad04[3];
    u32 madr;
    u32 pad14[7];
    u32 tadr;
    u32 pad34[3];
    u32 asr1;
    u32 pad44[3];
    u32 asr0;
    u32 pad54[11];
    u32 sadr;
} DmaCh;
extern volatile DmaCh *D_003F8980[10];
extern s32 D_003F89C0[10];

s32 func_0027C278(s32 arg0) {
    u8 buf[0x20];
    s32 i;
    s32 enabled;
    enabled = (*((volatile u32 *) 0x1000E000)) & 1;
    for (i = 0; i < 10; i++) {
        if (D_003F89C0[i] != 0) {
            D_003F8980[i]->sadr = 0;
            D_003F8980[i]->chcr = 0;
            D_003F8980[i]->tadr = 0;
            D_003F8980[i]->madr = 0;
            D_003F8980[i]->asr0 = 0;
            D_003F8980[i]->asr1 = 0;
        }
    }
    *((volatile u32 *) 0x1000E010) = 0xFF1F;
    *((volatile u32 *) 0x1000E010) &= 0xFF1F0000;
    func_0027C218(buf, 0x14);
    sceDmaPutEnv(buf);
    if (arg0 == 1) {
        *((volatile u32 *) 0x1000E000) |= 1;
    }
    return enabled;
}
