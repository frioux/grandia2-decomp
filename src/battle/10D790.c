#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Arg10D790;

extern void func_0010D7D8(Arg10D790 *, u32 *);

/* Hands one value to func_0010D7D8 for a flag word, then marks the word. */
void func_0010D790(u32 *flags, s32 arg1) {
    Arg10D790 arg;

    arg.unk0 = 0;
    arg.unk4 = arg1;
    func_0010D7D8(&arg, flags);
    *flags |= 0x20000000;
}
