#include "common.h"

void func_0027C128(void) {
}

typedef struct {
    s32 unk0[21];
} S;
s32 audioDecCreate(S *s, s32 a, s32 b, s32 c) {
    s->unk0[12] = a;
    s->unk0[15] = b;
    s->unk0[18] = c;
    s->unk0[0] = 0;
    s->unk0[11] = 0;
    s->unk0[13] = 0;
    s->unk0[14] = 0;
    s->unk0[16] = 0;
    s->unk0[20] = 0;
    s->unk0[19] = 0;
    return 1;
}
