/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u8 pad0[0x94];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
} State;
typedef struct {
    u8 pad0[0x40];
    State *state;
} Decoder;

void sceMpegSetDecodeMode(Decoder *d, s32 a, s32 b, s32 c) {
    State *state = d->state;

    state->unk94 = a;
    state->unk98 = b;
    state->unk9C = c;
}
