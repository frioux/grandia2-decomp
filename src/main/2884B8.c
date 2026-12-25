#include "common.h"

typedef struct {
    u8 pad0[0x70];
    s32 unk70;
    s64 unk78;
} State;
typedef struct {
    u8 pad0[0x40];
    State *state;
} Decoder;

void func_002884B8(Decoder *d, s64 value) {
    State *state = d->state;

    state->unk70 = 1;
    state->unk78 = value;
}
