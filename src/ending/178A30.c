#include "common.h"

extern s32 D_0017FA60;
extern s32 D_0017FA6C;
extern s32 D_0017FA70;
extern s32 D_0017FA74;
extern s32 D_0017FA78;
extern s32 D_0017FA7C;
extern s32 D_0017FA80;
extern s32 D_0017FA84;
extern s32 D_0017FA88;
extern s32 D_0017FA8C;
extern s32 D_0017FA90;
extern s32 D_0017FAC8;
extern u8 D_0017FC38[];
extern s32 D_0018285C;
extern s32 D_00182864;
extern u8 D_00182F00[];

void func_00179880(s32);
s32 func_0017B438(u8 *);
void func_0017C048(void);
void func_0017D1A8(s32);

void func_00178A30(void) {
    (*((void (**)(s32)) 0x100A3C))(0);
    (*((void (**)(u8 *)) 0x1008AC))(D_0017FC38);
    func_0017D1A8(D_0018285C);
    func_0017D1A8(D_0017FAC8);
    func_0017D1A8(D_0017FA60);
    func_0017D1A8(D_00182864);
    (*((void (**)(void)) 0x100654))();
    (*((void (**)(void)) 0x10065C))();
    func_00179880(1);
    func_0017C048();
    func_0017B438(D_00182F00);
    (*((void (**)(s32 *, s32 *)) 0x1017B8))(&D_0017FA80, &D_0017FA84);
    D_0017FA88 = (*((s32 (**)(s32)) 0x100420))(0);
    D_0017FA90 = (*((s32 (**)(s32)) 0x100420))(2);
    D_0017FA8C = (*((s32 (**)(s32)) 0x100420))(1);
    if (((((D_0017FA80 != D_0017FA6C) || (D_0017FA84 != D_0017FA70)) || (D_0017FA88 != D_0017FA74)) || (D_0017FA90 != D_0017FA7C)) || (D_0017FA8C != D_0017FA78)) {
        for (;;) {
            (*((void (**)(s32, char *, s32, s32)) 0x100810))(0x20003, STR_00182F08, D_0017FA6C, D_0017FA80);
            (*((void (**)(s32, char *, s32, s32)) 0x100810))(0x20004, STR_00182F28, D_0017FA70, D_0017FA84);
            (*((void (**)(s32, char *, s32, s32)) 0x100810))(0x20005, STR_00182F48, D_0017FA74, D_0017FA88);
            (*((void (**)(s32, char *, s32, s32)) 0x100810))(0x20006, STR_00182F68, D_0017FA7C, D_0017FA90);
            (*((void (**)(s32, char *, s32, s32)) 0x100810))(0x20007, STR_00182F88, D_0017FA78, D_0017FA8C);
            (*((void (**)(void)) 0x103E04))();
            (*((void (**)(void)) 0x100AB0))();
        }
    }
}
