#include "common.h"

typedef struct {
    s32 state;
    s32 flags;
    f32 time;
    void *data;
} Unk16E9D8;

typedef struct {
    s32 id;
} Unk12EB70;

extern Unk16E9D8 fxCastAuras[];
extern s32 btlPhase;
extern void FxCastAuraDraw(Unk12EB70 *);
extern void FxCastMotesDraw(Unk12EB70 *);
extern void FxStatusIconsDraw(Unk12EB70 *);
extern void FxFailLabelDraw(Unk12EB70 *);
extern void FxStoredDamageMarkDraw(Unk12EB70 *);

void FxUnitDraw(Unk12EB70 *p) {
    if (btlPhase != 0x80) {
        return;
    }
    if (fxCastAuras[p->id].state > 0) {
        switch (fxCastAuras[p->id].state) {
        case 1:
            FxCastAuraDraw(p);
            break;
        case 3:
            FxCastMotesDraw(p);
            break;
        }
    }
    FxStatusIconsDraw(p);
    FxFailLabelDraw(p);
    FxStoredDamageMarkDraw(p);
}

typedef struct {
    void *pieces;
    s32 count;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 arg;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
} Trail12ECA0;

typedef struct {
    u8 pad0[8];
    u32 flags;
} Unit12ECA0;

extern Trail12ECA0 *fxAfterimage;
extern void *BattleAlloc(s32);
extern void FxAfterimageUpdate(Unit12ECA0 *);

/* Starts the one trail that follows a unit, if none is running. */
void FxAfterimageStart(Unit12ECA0 *unit, s32 count, s32 arg) {
    if (fxAfterimage == NULL) {
        Trail12ECA0 *trail;

        unit->flags |= 2;
        trail = BattleAlloc(0x38);
        fxAfterimage = trail;
        trail->pieces = BattleAlloc(count * 0x2C);
        trail->count = count;
        trail->arg = arg;
        trail->unk8 = 0;
        trail->unkC = 0;
        trail->unk10 = 0;
        trail->unk18 = 0.4f;
        trail->unk28 = 0.2f;
        trail->unk30 = trail->unk34 = trail->unk1C = trail->unk20 = trail->unk24 = 0.5f;
        trail->unk2C = 0.5f;
        FxAfterimageUpdate(unit);
    }
}
