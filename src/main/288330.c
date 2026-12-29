/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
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

extern void _sceMpegResetMpeg2Flag();
extern void _sceMpegResetIpu();
extern s32 _sceMpegBitstreamFramenum;
extern Stream *_sceMpegFwdRefFrame;
extern Stream *_sceMpegBwdRefFrame;
extern Stream *_sceMpegFwdRefTop;
extern Stream *_sceMpegBwdRefTop;
extern Stream *_sceMpegFwdRefBottom;
extern Stream *_sceMpegBwdRefBottom;

void sceMpegGetDecodeMode(Decoder *d, s32 *a, s32 *b, s32 *c) {
    State *state = d->state;

    *a = state->unk94;
    *b = state->unk98;
    *c = state->unk9C;
}

s32 sceMpegIsEnd(Decoder *d) {
    return d->state->unk0;
}

s32 sceMpegIsRefBuffEmpty(Decoder *d) {
    return d->state->unk4 == 0;
}

void sceMpegReset(Decoder *d) {
    State *state = d->state;

    state->unk0 = 0;
    state->unk4 = 0;
    state->unk8 = 0;
    d->unk8 = 0;
    state->unk80 = -1;
    state->unkAC = 0;
    _sceMpegResetIpu();
    _sceMpegBitstreamFramenum = 0;
    _sceMpegResetMpeg2Flag();
}

s32 sceMpegClearRefBuff(void) {
    if (_sceMpegFwdRefFrame != 0) {
        _sceMpegFwdRefFrame->unk28 = 0;
    }
    if (_sceMpegFwdRefTop != 0) {
        _sceMpegFwdRefTop->unk28 = 0;
    }
    if (_sceMpegFwdRefBottom != 0) {
        _sceMpegFwdRefBottom->unk28 = 0;
    }
    if (_sceMpegBwdRefFrame != 0) {
        _sceMpegBwdRefFrame->unk28 = 0;
    }
    if (_sceMpegBwdRefTop != 0) {
        _sceMpegBwdRefTop->unk28 = 0;
    }
    if (_sceMpegBwdRefBottom != 0) {
        _sceMpegBwdRefBottom->unk28 = 0;
    }
    return 1;
}
