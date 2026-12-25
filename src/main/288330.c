#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x74];
    s32 unk80;
    u8 pad84[0x10];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[0xC];
    s32 unkAC;
} State;
typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0x34];
    State *state;
} Decoder;
typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Stream;

extern void func_00288AD0();
extern void func_00288BB8();
extern s32 D_003F8CC4;
extern Stream *D_003F8BC0;
extern Stream *D_003F8BC4;
extern Stream *D_003F8BCC;
extern Stream *D_003F8BD0;
extern Stream *D_003F8BD8;
extern Stream *D_003F8BDC;

void func_00288330(Decoder *d, s32 *a, s32 *b, s32 *c) {
    State *state = d->state;

    *a = state->unk94;
    *b = state->unk98;
    *c = state->unk9C;
}

s32 func_00288350(Decoder *d) {
    return d->state->unk0;
}

s32 func_00288360(Decoder *d) {
    return d->state->unk4 == 0;
}

void func_00288370(Decoder *d) {
    State *state = d->state;

    state->unk0 = 0;
    state->unk4 = 0;
    state->unk8 = 0;
    d->unk8 = 0;
    state->unk80 = -1;
    state->unkAC = 0;
    func_00288BB8();
    D_003F8CC4 = 0;
    func_00288AD0();
}

s32 func_002883B0(void) {
    if (D_003F8BC0 != 0) {
        D_003F8BC0->unk28 = 0;
    }
    if (D_003F8BCC != 0) {
        D_003F8BCC->unk28 = 0;
    }
    if (D_003F8BD8 != 0) {
        D_003F8BD8->unk28 = 0;
    }
    if (D_003F8BC4 != 0) {
        D_003F8BC4->unk28 = 0;
    }
    if (D_003F8BD0 != 0) {
        D_003F8BD0->unk28 = 0;
    }
    if (D_003F8BDC != 0) {
        D_003F8BDC->unk28 = 0;
    }
    return 1;
}
