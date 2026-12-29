/* score 582. The first block is scheduled differently. */
#include "common.h"

typedef struct Text {
    f32 pos[3];
    f32 scale[2];
    s32 unk14;
    void *unk18;
    void *unk1C;
} __attribute__((aligned(16))) Text;
typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;
typedef struct Chr {
    u8 pad0[2];
    s16 member;
    u8 pad4[0x20];
    Model *model;
} Chr;
typedef struct Member {
    u8 pad0[0x67];
    u8 status;
    u8 pad68[4];
} Member;
typedef struct Party {
    s16 unk0;
    s16 count;
} Party;
extern u8 D_00238D56;
extern f32 D_00238DD8[];
extern Party D_00239840;
extern u8 D_002397C0[];
extern u8 D_00242258[];
extern u8 D_00246DC0[];
extern u8 D_00246DB0[];
extern Member *D_0023A360;

s32 ScriptFlagTestBit(s32, s32, s32);
Chr *func_001CEE38(s32);

void func_001DA7D0(void) {
    Text t;
    s32 i;
    s32 k;
    do {
        if (D_00238D56 != 0) {
            t.scale[0] = 1.0f;
            t.unk14 = 0;
            t.scale[1] = 1.0f;
            t.unk1C = D_00242258;
            t.unk18 = D_002397C0;
            t.pos[2] = D_00238DD8[2] + 0.0f;
            t.pos[1] = D_00238DD8[1] + 250.0f;
            t.pos[0] = D_00238DD8[0] + 0.0f;
            ((void (*)(Text *, s32, s32)) (*((s32 *) 0x100618)))(&t, (s32) (D_00238DD8[3] - 1.0f), 0x30);
        }
    }
    while (0);
    for (i = 0; i < D_00239840.count; i++) {
        if (ScriptFlagTestBit(0x19, 0, 1) != 0) {
            Chr *c = func_001CEE38(i);
            Member *m = &D_0023A360[c->member - 1];
            u8 *seen = &D_00246DB0[i];
            if (m->status != (*seen)) {
                D_00246DC0[i] = m->status & (~(*seen));
                *seen = m->status;
            }
            if (D_00246DC0[i] != 0) {
                Model *model = c->model;
                t.scale[0] = 2.0f;
                t.scale[1] = 2.0f;
                t.pos[0] = model->pos[0] + 0.0f;
                t.pos[1] = model->pos[1] + 200.0f;
                t.pos[2] = model->pos[2] + 0.0f;
                t.unk14 = 0;
                t.unk18 = D_002397C0;
                t.unk1C = D_00242258;
                for (k = 0; k < 8; k++) {
                    if ((D_00246DC0[i] >> k) & 1) {
                        ((void (*)(Text *, s32, s32)) (*((s32 *) 0x100618)))(&t, k, 0x30);
                    }
                }
            }
        } else {
            D_00246DC0[i] = 0;
        }
    }
}
