/* Score 60: right length; registers, operands or order differ. */
#include "common.h"

//{
extern struct { s32 base; s32 next; } D_00238C90;
//|
extern struct { s32 base; volatile s32 next; } D_00238C90;
//|
extern struct { volatile s32 base; s32 next; } D_00238C90;
//|
extern s32 D_00238C90[];
//}
extern u8 D_0023A1A8[];
//{
extern s32 *D_00246D90;
//|
extern s32 *volatile D_00246D90;
//|
extern volatile s32 *D_00246D90;
//}
extern s32 func_002093F8(void *p);
//{
extern s32 func_00209718(void);
//|
extern void func_00209718(void);
//}

void func_001D3CF8(void) {
    func_002093F8(D_0023A1A8);
    func_00209718();
    //{
    D_00238C90.next = D_00238C90.base;
    *D_00246D90 = 0;
    //|
    *D_00246D90 = 0;
    D_00238C90.next = D_00238C90.base;
    //|
    D_00238C90[1] = D_00238C90[0];
    *D_00246D90 = 0;
    //|
    {
        s32 b = D_00238C90.base;
        s32 *p = D_00246D90;

        D_00238C90.next = b;
        *p = 0;
    }
    //|
    D_00238C90.next = D_00238C90.base, *D_00246D90 = 0;
    //}
}
