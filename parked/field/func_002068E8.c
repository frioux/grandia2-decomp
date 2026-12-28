/* score 245 - register order in the setup stores and the final loop */
#include "common.h"

typedef struct {
    u8 pad0[0x524];
    u8 members;
} Save;

extern s8 D_002396D8;
extern s8 D_002396F1;
extern s8 D_002397FD;
extern s8 D_00239800;
extern s8 D_00239808;
extern Save *D_0023A358;
extern s32 D_0023A3A4;
extern s8 D_002473F0[];
extern void func_001F5AF0(s32);
extern void func_00206CA8(void);
extern void func_00207578(s32, s32, s32);
extern void func_0021A548(s32);

/* sets up the font and the variables a new game starts with */
void func_002068E8(void) {
    s32 i;

    D_002473F0[0] = 1;
    D_002473F0[1] = 2;
    D_002473F0[2] = 4;
    D_002473F0[3] = 6;
    for (i = 4; i < 10; i++) {
        D_002473F0[i] = 4;
    }
    func_00206CA8();
    if (D_002396D8 == 0) {
        D_002396F1 = 1;
        D_00239800 = 0;
        D_00239808 = 0;
        D_002397FD = 0;
        func_0021A548(0);
    }
    if (D_0023A3A4 & 0x10) {
        D_002397FD = 0;
    }
    func_00207578(0x19, 6, D_002396D8);
    func_00207578(0x19, 7, D_002397FD);
    if (!(D_0023A3A4 & 1)) {
        if (D_0023A3A4 & 0x10) {
            D_0023A358->members = 0;
        } else {
            func_001F5AF0(D_002396F1);
            for (i = 0; i < 4; i++) {
                D_0023A358->members |= 1 << (8 - D_002473F0[i]);
            }
        }
    }
}
