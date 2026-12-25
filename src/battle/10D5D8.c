#include "common.h"

typedef struct {
    u32 *flags;
} Unk10D5D8;

typedef struct {
    Unk10D5D8 *unk0;
    s32 unk4;
    s32 unk8;
} Arg10D640;

extern void func_0010D640(Arg10D640 *, Unk10D5D8 *);

void func_0010D5D8(Unk10D5D8 *a, Unk10D5D8 *b, s32 c) {
    Arg10D640 arg;

    arg.unk0 = b;
    arg.unk8 = c;
    arg.unk4 = 0;
    func_0010D640(&arg, a);
    *a->flags |= 0x40000000;
    *b->flags |= 0x40000000;
}
