#include "common.h"

void func_00255670(void) {
}

void func_00255678(void) {
}

typedef struct  {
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
extern void iopBusyWait(void);
extern void iopUpdate(void);

s32 gdFsReqDrvRead(S *s, s32 sectors) {
    while (fsRead(s->file, sectors) != 0) {
        iopBusyWait();
        iopUpdate();
    }
    s->unk20 = s->unk18 = 0;
    s->total = sectors;
    s->state = 2;
    return sectors;
}
