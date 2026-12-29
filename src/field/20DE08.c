#include "common.h"
#include "slots.h"

extern void ChrModelDraw(s32);
extern u8 gDebugDispFlags;
extern s32 *fldModelTable;

typedef struct {
    u8 pad0[0x4];
    s32 unk4;
} S20DE08_new_var;

void FldObjDrawAll(void) {
        s32 temp_s0;
        s32 var_s1;
        S20DE08_new_var *new_var; /* matching quirk */
        if (gDebugDispFlags & 4) {
                var_s1 = 0;
                {
                        while (var_s1 < (*fldModelTable)) {
                                new_var = &fldModelTable[var_s1];
                                temp_s0 = new_var->unk4;
                                if (temp_s0 != 0) {
                                        (*((s32 (**)(s32)) njControl3DSlot))(0x40100000);
                                        ChrModelDraw(temp_s0);
                                        (*((s32 (**)(s32)) njControl3DSlot))(0x40100000);
                                }
                                var_s1 += 1;
                        }
                }
        }
}
