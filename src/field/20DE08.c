#include "common.h"
#include "slots.h"

extern void func_00217190(s32);
extern u8 D_0023980C;
extern s32 *evtAreaTable;

void func_0020DE08(void) {
        s32 temp_s0;
        s32 var_s1;
        s32 *new_var;
        if (D_0023980C & 4) {
                var_s1 = 0;
                {
                        while (var_s1 < (*evtAreaTable)) {
                                new_var = &evtAreaTable[var_s1];
                                temp_s0 = *((s32 *) (((u8 *) new_var) + 4));
                                if (temp_s0 != 0) {
                                        (*((s32 (**)(s32)) njControl3DSlot))(0x40100000);
                                        func_00217190(temp_s0);
                                        (*((s32 (**)(s32)) njControl3DSlot))(0x40100000);
                                }
                                var_s1 += 1;
                        }
                }
        }
}
