/* permuter best, score 175 (it may carry permuter constructs). */
#include "common.h"

typedef struct  {
    s32 unk0;
    void *file;
    u8 pad[0x10];
    s32 unk18;
    s32 unk1C;
    u8 pad20[0x30];
    s16 state;
} S;
extern s32 D_0040A6CC;
extern s32 fsRead(void *, s32);
extern s32 fsAvailable(void *, s32);
extern s32 fsTransfer(void *, u8 *, s32);
extern void func_00279E00(void);
extern void iopUpdate(void);
extern void FlushCache(s32);

s32 func_00255538(S *s, s32 sectors, u8 *dst) {
    s32 done;
    u8 *p;
    while (fsRead(s->file, sectors) != 0) {
        func_00279E00();
        iopUpdate();
    }
    s->unk1C = sectors;
    s->unk18 = 0;
    s->state = 4;
    D_0040A6CC = 1;
    done = 0;
    p = dst;
    while (done < sectors) {
        s32 n;
        func_00279E00();
        iopUpdate();
        n = fsAvailable(s->file, 0);
        if (n != 0) {
            FlushCache(0);
            while (fsTransfer(s->file, p, n) != n) {
                func_00279E00();
                iopUpdate();
            }
            do {
                s->unk18 += n;
            }
            while (0);
            done += n;
            do {
                p += ((((n << 11) & 0xFF) & 0xFF) & 0xFF) & 0xFF;
            }
            while (0);
        }
    }
    D_0040A6CC = 0;
    s->state = 0;
    return 0;
}
