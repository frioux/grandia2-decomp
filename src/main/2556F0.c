#include "common.h"

typedef struct {
    s32 unk0;
    void *file;
    u8 pad[0x10];
    s32 unk18;
    s32 total;
    s32 unk20;
    u8 pad24[0x2C];
    s16 state;
} S;
extern s32 fsRead(void *, s32);
extern void func_00279E00(void);
extern void iopUpdate(void);

s32 func_002556F0(S *s, s32 sectors, s32 arg) {
    while (fsRead(s->file, sectors) != 0) {
        func_00279E00();
        iopUpdate();
    }
    s->unk20 = arg;
    s->state = 2;
    s->total = sectors;
    s->unk18 = 0;
    return sectors;
}
