#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    u8 pad20[0x28];
    s32 state;
    u8 pad4C[0x208];
} Unit0011B6A0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 timer;
} Unk001656D0;

extern s32 D_00165640;
extern s32 D_00165648;
extern s32 D_00164E98[];
extern Unk001656D0 D_001656D0;
extern void func_00146F30(void);
extern void func_001472B8(void);
extern void func_00148CB8(void);
extern void func_00125100(void);
extern void func_0011B338(BattleUnit *);
extern void func_00148470(void);
extern void func_0011AA18(Unit0011B6A0 *);

void func_0011B6A0(void) {
    s32 i;
    s32 j;
    s32 *seen;
    Unit0011B6A0 *unit;

    switch (D_00165640) {
    case 1:
        func_00146F30();
        break;
    case 2:
        func_00148470();
        break;
    }
    seen = D_00164E98;
    for (j = 11; j >= 0; j--) {
        *seen++ = 0;
    }
    unit = (Unit0011B6A0 *)D_00161B18;
    for (i = 11; i >= 0; i--) {
        unit->unk10 = unit->unk14 = unit->unk18 = unit->unk1C = 0.0f;
        unit++;
    }
    unit = (Unit0011B6A0 *)D_00161B18;
    for (i = 0; i < 12; i++) {
        if (unit->state >= 2) {
            func_0011AA18(unit);
        }
        unit++;
    }
    if (D_001656D0.timer >= 2 && D_00165640 == 0x80 && D_00165648 == i) {
        D_001656D0.timer--;
    }
}

/* Draws what lies over the battle in its closing states, and the actors. */
void func_0011B7E0(void) {
    s32 i;
    BattleUnit *unit;

    switch (D_00165640) {
    case 0:
        return;
    case 1:
        func_001472B8();
        break;
    case 2:
        func_00148CB8();
        break;
    }
    (*(void (**)(s32))0x100594)(0x2500);
    func_00125100();
    for (i = 11, unit = D_00161B18; i >= 0; i--, unit++) {
        if (unit->state >= 2) {
            func_0011B338(unit);
        }
    }
    (*(void (**)(s32))0x100594)(0x100);
}
