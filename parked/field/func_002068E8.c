/* score 2275 - 6 instructions more than the disc, so the shape of the code differs */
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
extern void func_00206CA8(s32, s32, s32, s32);
extern void func_00207578(s32, s32, s32);
extern void func_0021A548(s32, s8 *, s8 *);

/* sets up the font and the variables a new game starts with */
void func_002068E8(void) {
    s32 i;
    s8 loaded;

    *(s8 *) 0x2473F0 = 1;
    *(s8 *) 0x240001 = 2;
    *(s8 *) 0x240002 = 4;
    *(s8 *) 0x240003 = 6;
    for (i = 4; i < 10; i++) {
        *(s8 *) (0x240000 + i) = 4;
    }
    func_00206CA8(i, 4, 1, 6);
    loaded = D_002396D8;
    if (loaded == 0) {
        D_002396F1 = 1;
        D_00239800 = 0;
        D_00239808 = 0;
        D_002397FD = 0;
        func_0021A548(0, &D_00239800, &D_00239808);
    }
    if (D_0023A3A4 & 0x10) {
        D_002397FD = 0;
    }
    func_00207578(0x19, 6, loaded);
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
