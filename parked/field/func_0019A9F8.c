/* PARKED at score 900: register allocation and instruction order differ. */
#include "common.h"

/* PARKED at score 900: the disc clears the three flag bits with three separate ands. */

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

Field *FldCamConfigGet(void);
Model *ChrTenantFindById(u8 id);
Effect *FldObjFindById(u8 id);
void PartyPickReset(void);
s32 FldInputLockSet(s32 a, s32 b);

void func_0019A9F8(Party *party)
{
  Field *info = FldCamConfigGet();
  s32 new_var;
  int new_var2;
  u32 i;
  new_var2 = 0;
  for (i = new_var2; i < 4; i++)
  {
    do {} while (0);
    party->shown[i] = new_var2;
    do {
    do {
    new_var = party->hidden;
    } while (0);
    } while (0);
    if (party->member[i] == 0xFF)
    {
      continue;
    }
    if (new_var == new_var2)
    {
      u8 *slot = &D_00237128[party->member[i]];
      Model *model = ChrTenantFindById(info->model[*slot][new_var2]);
      if (model != new_var2)
      {
        Effect *effect;
        do {} while (0);
        model->bit0 = new_var2;
        model->bit1 = new_var2;
        do {
        model->dirty = 1;
        } while (0);
        model->bit6 = new_var2;
        effect = FldObjFindById(info->model[*slot][new_var2]);
        if (effect != new_var2)
        {
          (((union { __typeof__((*(volatile __typeof__(effect->flags) *) &(effect->flags))) v; char b; } *) &(effect->flags))->v) |= 8;
        }
      }
    }
  }

  PartyPickReset();
  FldInputLockSet(1, new_var2);
}
