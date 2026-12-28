/* PARKED at score 950: register allocation and instruction order differ. */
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
Model *ChrTenantFindById(u8 id);
Effect *func_0020DDB8(u8 id);
void func_0019A848(void);
void FldInputLockSet(s32 a, s32 b);

void func_0019A9F8(Party *party)
{
  Field *info = func_001FCDD8();
  s32 new_var;
  u32 i;
  int new_var2;
  new_var2 = 0;
  for (i = new_var2; i < 4; i++)
  {
    party->shown[i] = new_var2;
    new_var = party->hidden;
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
        model->bit0 = new_var2;
        model->bit1 = new_var2;
        model->bit6 = new_var2;
        model->dirty = 1;
        effect = func_0020DDB8(info->model[*slot][new_var2]);
        if (effect != new_var2)
        {
          effect->flags |= 8;
        }
      }
    }
  }

  func_0019A848();
  FldInputLockSet(1, new_var2);
}
