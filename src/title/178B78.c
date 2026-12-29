#include "common.h"

extern s32 D_00187AB8;
extern s32 D_00187AC4;
extern s32 D_00187AC8;
extern s32 D_00187ACC;
extern s32 D_00187AD0;
extern s32 D_00187AD4;
extern s32 D_00187AD8;
extern s32 D_00187ADC;
extern s32 D_00187AE0;
extern s32 D_00187AE4;
extern s32 D_00187AE8;
extern s32 D_00187B20;
extern u8 D_00187C60[];
extern s32 D_00187CA0;
extern s32 D_0018BA7C;
extern s32 func_00179F70();
extern s32 func_0017A7E0();
extern s32 func_0017E408();
extern s32 func_00183B98();
extern void func_001852A0();
extern s32 func_001852E8();

void func_00178B78(void) {
    **(volatile s32 **)0x104010 = 0;
    /* matching quirk: this slot read through an s32 */
    ((void (*)(s32)) (*((s32 *) 0x100A3C)))(0);
    (*(void (**)(u8 *))0x1008AC)(D_00187C60);
    func_0017A7E0();
    (*(void (**)(s32))0x101798)(D_0018BA7C);
    func_001852A0(D_00187B20);
    func_001852A0(D_00187AB8);
    func_001852A0(D_00187CA0);
    (*(void (**)(void))0x100654)();
    (*(void (**)(void))0x10065C)();
    func_0017E408(1);
    func_00179F70();
    func_00183B98();
    (*(void (**)(s32 *, s32 *))0x1017B8)(&D_00187AD8, &D_00187ADC);
    D_00187AE0 = (*(s32 (**)(s32))0x100420)(0);
    D_00187AE8 = (*(s32 (**)(s32))0x100420)(2);
    D_00187AE4 = (*(s32 (**)(s32))0x100420)(1);
    if (func_001852E8() != 0) {
        if (((((D_00187AD8 != D_00187AC4) || (D_00187ADC != D_00187AC8)) || (D_00187AE0 != D_00187ACC)) || (D_00187AE8 != D_00187AD4)) || (D_00187AE4 != D_00187AD0)) {
            for (;;) {
                (*(void (**)(s32, char *, s32, s32))0x100810)(0x20003, STR_0018CA90, D_00187AC4, D_00187AD8);
                (*(void (**)(s32, char *, s32, s32))0x100810)(0x20004, STR_0018CAB0, D_00187AC8, D_00187ADC);
                (*(void (**)(s32, char *, s32, s32))0x100810)(0x20005, STR_0018CAD0, D_00187ACC, D_00187AE0);
                (*(void (**)(s32, char *, s32, s32))0x100810)(0x20006, STR_0018CAF0, D_00187AD4, D_00187AE8);
                (*(void (**)(s32, char *, s32, s32))0x100810)(0x20007, STR_0018CB10, D_00187AD0, D_00187AE4);
                (*(void (**)(void))0x103E04)();
                (*(void (**)(void))0x100AB0)();
            }
        }
    }
}
