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

extern Unk16E9D8 D_0016E9D8[];
extern s32 D_00165640;
extern void func_0012D358(Unk12EB70 *);
extern void func_0012DA98(Unk12EB70 *);
extern void func_0012E010(Unk12EB70 *);
extern void func_0012E358(Unk12EB70 *);
extern void func_0012E6E8(Unk12EB70 *);

void func_0012EBF8(Unk12EB70 *p) {
    if (D_00165640 != 0x80) {
        return;
    }
    if (D_0016E9D8[p->id].state > 0) {
        switch (D_0016E9D8[p->id].state) {
        case 1:
            func_0012D358(p);
            break;
        case 3:
            func_0012DA98(p);
            break;
        }
    }
    func_0012E010(p);
    func_0012E358(p);
    func_0012E6E8(p);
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

extern Trail12ECA0 *D_00165DA0;
extern void *func_0010F410(s32);
extern void func_0012EDF0(Unit12ECA0 *);

/* Starts the one trail that follows a unit, if none is running. */
void func_0012ECA0(Unit12ECA0 *unit, s32 count, s32 arg) {
    if (D_00165DA0 == NULL) {
        Trail12ECA0 *trail;

        unit->flags |= 2;
        trail = func_0010F410(0x38);
        D_00165DA0 = trail;
        trail->pieces = func_0010F410(count * 0x2C);
        trail->count = count;
        trail->arg = arg;
        trail->unk8 = 0;
        trail->unkC = 0;
        trail->unk10 = 0;
        trail->unk18 = 0.4f;
        trail->unk28 = 0.2f;
        trail->unk30 = trail->unk34 = trail->unk1C = trail->unk20 = trail->unk24 = 0.5f;
        trail->unk2C = 0.5f;
        func_0012EDF0(unit);
    }
}
