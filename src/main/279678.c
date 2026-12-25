#include "common.h"

typedef struct {
    s32 unk0[5];
    s32 unk14;
    s32 pad18[10];
    s32 sema;
} S;
extern s32 WaitSema(s32);
extern s32 SignalSema(s32);

void func_00279678(S *s) {
    WaitSema(s->sema);
    s->unk14 = (s->unk14 + 0x7FF) / 0x800 * 0x800;
    SignalSema(s->sema);
}
