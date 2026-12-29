/* The movie's audio decoder. */
#include "common.h"

typedef struct {
    s32 unk0[21];
} S;

extern void iopCommand(s32, s32, s32, s32);

void func_0027C128(void) {
}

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

s32 audioDecReset(void *arg0) {
    iopCommand(0x228, 1, 0, 0);
    *((s32 *) (((u8 *) arg0) + 0)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x2C)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x34)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x38)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x40)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x50)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
    return 0;
}

s32 audioDecDelete(void) {
    return 0x1;
}

s32 audioDecIsPreset(void *arg0) {
    return *(s32 *)((u8 *)(arg0) + 0x50) >= *(s32 *)((u8 *)(arg0) + 0x48);
}

s32 audioDecStart(s32 *arg0) {
    iopCommand(0x218, 1, 0, 0);
    *arg0 = 2;
    return 0;
}
