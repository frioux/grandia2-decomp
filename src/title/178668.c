#include "common.h"

extern void func_00178780();
extern s32 func_00178B78();
extern s32 func_00178F70();
extern s32 func_001860A0();
extern s32 D_00187A80;
extern s32 D_00187C24;
extern volatile s32 D_00187C2C;
extern s32 D_0018BA78;

s32 func_00178668(s32 a, s32 b) {
    s32 done;

    func_001860A0();
    (*(s32 (**)(char *))0x103E40)(STR_0018CA80);
    
    (*(s32 (**)(s32))0x100958)(0);

    D_00187C24 = a;
    D_0018BA78 = b;
    func_00178780();
    D_00187A80 = 0;
    do {
        D_00187C2C = 0;
        done = func_00178F70();
        (*(void (**)(void))0x102230)();
        if (D_00187C2C == 0 && D_00187C2C == 0) {
            do {
            } while (D_00187C2C == 0);
        }
        (*(void (**)(void))0x103E04)();
        (*(void (**)(void))0x100AB0)();
    } while (done == 0);
    func_00178B78();
    return D_00187C24;
}
