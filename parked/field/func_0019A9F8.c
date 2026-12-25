#include "common.h"

/* PARKED at score 1570: the disc clears the three flag bits with three separate ands. */

typedef struct {
    s32 hidden;
    s32 member[4];
    s32 shown[4];
} Party;

typedef struct {
    u8 pad0[8];
    u16 bit0 : 1;
    u16 bit1 : 1;
    u16 bit2 : 4;
    u16 bit6 : 1;
    u16 rest : 9;
    u16 dirty : 1;
    u16 other : 15;
} Model;

typedef struct {
    u8 pad0[0x40];
    u8 model[4][2]; /* model number of each slot */
} Field;

typedef struct {
    s32 unk0;
    u32 flags;
} Effect;

extern u8 D_00237128[]; /* slot of each member */

Field *func_001FCDD8(void);
Model *func_001D5238(u8 id);
Effect *func_0020DDB8(u8 id);
void func_0019A848(void);
void func_00207688(s32 a, s32 b);

void func_0019A9F8(Party *party) {
    Field *info = func_001FCDD8();
    u32 i;

    for (i = 0; i < 4; i++) {
        party->shown[i] = 0;
        if (party->member[i] == 0xFF) {
            continue;
        }
        if (party->hidden == 0) {
            u8 *slot = &D_00237128[party->member[i]];
            Model *model = func_001D5238(info->model[*slot][0]);

            if (model != 0) {
                Effect *effect;

                model->bit0 = 0;
                model->bit1 = 0;
                model->bit6 = 0;
                model->dirty = 1;
                effect = func_0020DDB8(info->model[*slot][0]);
                if (effect != 0) {
                    effect->flags |= 8;
                }
            }
        }
    }
    func_0019A848();
    func_00207688(1, 0);
}
