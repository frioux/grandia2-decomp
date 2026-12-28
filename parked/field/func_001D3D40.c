/* Score 165: right length; registers, operands or order differ. */
#include "common.h"

extern struct  {

    s32 base;
    s32 next;
} D_00238C90;
extern u8 D_0023A1A8[];
extern s32 *D_00239ED4;
extern s32 *D_00246D90[];
extern void func_002093F8(void *p);
extern void func_0020D460(void);
extern void func_00209678(void);

void func_001D3D40(void) {
    func_002093F8(D_0023A1A8);
    func_0020D460();
    func_00209678();
    {
        s32 base;

        base = D_00238C90.base;
        *D_00246D90[0] = *D_00239ED4 = 0;
        D_00238C90.next = base;
    }
}
