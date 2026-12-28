/* PARKED at score 75: the disc copies the argument to v1 first. */
#pragma nosched
#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 sound;
    void *source;
    s32 unkC;
} Request;

/* Hands a bank already in memory to the sound driver. */
void func_0019CAB0(s16 *bank) {
    Request r;
    r.unk0 = 0;
    r.sound = *bank;
    r.source = bank;
    do {
    }
    while (0);
    r.unkC = 0;
    (*((s32 (**)()) sdLoadBankSlot))(&r, bank);
    sdFlush();
}
