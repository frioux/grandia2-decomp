#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Arg10D790;

extern void ModelTreeToggleNth(Arg10D790 *, u32 *);

/* Hands one value to ModelTreeToggleNth for a flag word, then marks the word. */
void ModelToggleNodeHidden(u32 *flags, s32 arg1) {
    Arg10D790 arg;

    arg.unk0 = 0;
    arg.unk4 = arg1;
    ModelTreeToggleNth(&arg, flags);
    *flags |= 0x20000000;
}
