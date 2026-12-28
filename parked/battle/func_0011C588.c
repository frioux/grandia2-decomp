/* Parked: score 360. Status effects; a few stores and one argument are scheduled differently. */
#include "common.h"

typedef struct  {
    s32 unk0;
    u8 pad4[0x38];
    f32 unk3C;
    u8 pad40[0x14];
    s32 unk54;
    u8 pad58[8];
    s32 flags;
    u8 pad64[0x10];
    s32 unk74;
    u8 pad78[8];
    s32 voice;
    u8 pad84[0x24];
    s32 unkA8;
    u8 padAC[0x14];
    s32 unkC0;
    f32 unkC4;
    f32 unkC8;
    f32 unkCC;
    f32 unkD0;
    f32 unkD4;
    s32 unkD8;
    s32 unkDC;
    s32 unkE0;
    u8 padE4[0x3C];
    s32 *kind;
} Unit0011C588;
typedef struct  {
    u8 pad0[0xC];
    s32 unkC;
    s32 unk10;
    u8 pad14[0x84];
    s32 immune;
    s32 status;
    u8 padA0[0x44];
    s32 unkE4;
    s32 unkE8;
    s32 unkEC;
    s32 unkF0;
    s32 unkF4;
    s32 unkF8;
    s32 unkFC;
    u8 pad100[0x10];
    s32 unk110;
    s32 unk114;
} State0011C588;
extern s32 D_00164AC8;
extern f32 D_001656D0[];
extern s32 SePlay();
extern s32 func_0011C9A8(Unit0011C588 *unit, s32 value, s32 kind, f32 amount);
extern void func_001383A8();
extern void func_0011A2C8(Unit0011C588 *unit, s32 state);

s32 func_0011C588(Unit0011C588 *unit, s32 flags) {
    State0011C588 *state = (State0011C588 *) (((u8 *) unit) + 0x124);
    if (flags <= 0xFFFF) {
        flags &= ~state->immune;
        if (flags & 0x80) {
            flags = 0x80;
            state->unk10 = 0;
            state->status = flags;
            state->unkF0 = 0;
            state->unkEC = 0;
            do {
            }
            while (0);
            state->unkE8 = 0;
            state->unkE4 = 0;
            SePlay(0x18, &unit->voice);
        } else {
            state->status |= flags;
            if (state->status & 0x10) {
                state->status &= ~1;
                flags &= ~1;
            }
            if (state->status & 4) {
                state->status &= ~2;
                flags &= ~2;
            }
            if (flags != 0) {
                SePlay(0x11, &unit->voice);
            }
            if (flags & 0x11) {
                state->unkFC = state->unk114;
            }
            if (flags & 6) {
                if (unit->unk0 >= 4) {
                    unit->unk74 = 5;
                }
                do {
                    func_0011C9A8(unit, unit->unkA8, 0x42, 0.0f);
                    unit->unkDC = 0x80;
                    unit->unkE0 = 1;
                    unit->flags &= 0xFFFFFFFB;
                    unit->unkD4 = 1.0f;
                    unit->unkD0 = 0.0f;
                }
                while (0);
                unit->unkC0 = 0;
                unit->unkC8 = 1.0f;
                unit->unkCC = 0.0f;
                unit->unkD8 = 0;
                if (flags & 2) {
                    state->unkF4 = (s32) ((state->unk110 * (((((s32 (*)(void)) (*((s32 *) 0x101970)))() * (1.0f / 32768.0f)) * 0.5f) + 0.75f)) * 1.5f);
                } else {
                    state->unkF4 = (s32) (state->unk110 * (((((s32 (*)(void)) (*((s32 *) 0x101970)))() * (1.0f / 32768.0f)) * 0.5f) + 0.75f));
                }
            }
            if (flags & 8) {
                if (unit->unk0 >= 4) {
                    unit->unk74 = 5;
                }
                func_0011C9A8(unit, unit->unkA8, 0x41, 0.0f);
                unit->unkDC = 0x80;
                unit->unkE0 = 1;
                unit->flags &= 0xFFFFFFFB;
                unit->unkC8 = 1.0f;
                unit->unkC0 = 0;
                unit->unkCC = 0.0f;
                unit->unkD4 = 1.0f;
                unit->unkD8 = 0;
                unit->unkD0 = 0.0f;
                state->unkF8 = (s32) ((state->unk110 * (((((s32 (*)(void)) (*((s32 *) 0x101970)))() * (1.0f / 32768.0f)) * 0.5f) + 0.75f)) * 2.0f);
            }
        }
        func_001383A8(unit, flags);
        return flags;
    } else {
        flags &= state->status;
        state->status &= ~flags;
        if (flags & 0x80) {
            if (unit->unk0 < 4) {
                D_00164AC8++;
                state->unk10 = state->unkC;
                state->status = 0;
                unit->flags = 0;
                unit->unkE0 = 0;
                unit->unkDC = 0x80;
                func_0011A2C8(unit, 0x40);
                unit->flags |= 8;
                unit->unk54 = 1;
unit->unkC0 = 1;
                unit->unk3C = 0.5f;
                unit->unkC4 = -64.0f;
                unit->unkC8 = 1.0f;
                if ((*unit->kind) == 3) {
                    D_001656D0[0] += ((((s32 (*)(void)) (*((s32 *) 0x101970)))() * (1.0f / 32768.0f)) * 20.0f) + 30.0f;
                    if (100.0f <= D_001656D0[0]) {
                        D_001656D0[1] = 0.25f;
                    }
                }
            }
        }
    }
    return flags;
}
