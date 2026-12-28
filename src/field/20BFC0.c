#include "common.h"

extern s32 SndLoadCommonBank();
extern s32 SndLoadFieldBank();
extern s32 func_002075C0();
extern s32 func_00207950();
extern void *func_00209950();
extern s32 func_0020BBF0();
extern s32 func_0020BCE8();
extern s32 func_0020CDE0();
extern s32 D_0023A34C;
extern s32 D_0023A8C0;
extern s32 D_248580;
extern s32 D_248700;

void func_0020BFC0(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp[16];
    s32 *temp_a2;
    void *temp_v0;
    temp_v0 = &D_248580;
    ;
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 1)) = 1;
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 2)) = (s8) (arg0 & 1);
    temp_a2 = (s32 *) ((arg1 * 4) + ((u8 *) (&D_0023A8C0)));
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 0)) = arg1;
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 3)) = 1;
    (*((s32 (**)()) 0x1019AC))(sp, *temp_a2);
    (*((s32 (**)(void *, s32 *)) 0x1019A8))(sp, STR_00244E88);
    (*((s32 (**)(s32)) 0x1003A4))(D_0023A34C);
    func_00207950(0x82, sp, &D_248700, 3);
    if (((arg1 == 3) && (func_0020CDE0(2) != 0)) && (func_002075C0(0x19, 3, 1) != 0)) {
        SndLoadFieldBank();
    } else {
        SndLoadCommonBank(arg1);
    }
    func_0020BBF0(arg0, arg1, arg2);
    *((s16 *) (((u8 *) func_00209950(func_0020BCE8(arg0, arg1, arg2))) + 2)) = (s16) arg1;
}
